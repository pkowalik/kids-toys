"""Films a toy: plays the moves its real program made (from core/pc/play.cpp) on its 3D model.

    pip install mujoco numpy opencv-python
    core/pc/build.sh toys/08-bedtime-bear /tmp/bear && /tmp/bear script.txt moves.csv sound.wav
    python core/pc/film.py toys/08-bedtime-bear/hardware/model.json moves.csv film.mp4 --sound sound.wav

Walking toys (--walk) are not just played back: their motors push against a simulated floor with gravity,
so if the walk were wrong, the toy would fall over in the film.
"""
import argparse
import base64
import csv
import json
import subprocess
from pathlib import Path

import mujoco
import numpy as np


def load(path):
    """Reads the model file and joins everything that moves together into one group."""
    d = json.loads(Path(path).read_text())
    shapes = {}
    for k, s in d["shapes"].items():
        p = np.frombuffer(base64.b64decode(s["positions"]), np.float32).reshape(-1, 3)
        i = np.frombuffer(base64.b64decode(s["indices"]), np.uint32).reshape(-1, 3)
        shapes[k] = (p.astype(float), i.astype(int))
    links = d["plan"]["linkage"]["joints"]
    # The first group is what stands still: every part that isn't attached to another one.
    held = {x["ends"][1]["body"] for x in links if x["ends"][0]["body"] is not None}
    still = [b for b in range(len(d["bodies"])) if b not in held]
    group, groups = dict.fromkeys(still, 0), [{"parent": -1, "hinges": [], "bodies": still}]  # body number -> group number
    left = [x for x in links if x["ends"][0]["body"] is not None]
    while left:
        ready = [x for x in left if x["ends"][0]["body"] in group]
        if not ready:
            raise SystemExit("some parts of the model aren't joined to the rest")
        for link in ready:
            left.remove(link)
            a, b = link["ends"][0]["body"], link["ends"][1]["body"]
            hinges = list(range(link["hinges"]["start"], link["hinges"]["end"]))
            if hinges:
                groups.append({"parent": group[a], "hinges": hinges, "bodies": []})
                group[b] = len(groups) - 1
            else:
                group[b] = group[a]
            groups[group[b]]["bodies"].append(b)
    return d, shapes, groups


def rgba(c, alpha=1):
    c = (c or "#cccccc").lstrip("#")
    return [int(c[i:i + 2], 16) / 255 for i in (0, 2, 4)] + [alpha]


def build(d, shapes, groups, walk=False, force=0.17, wall="#bfe3df", floor="#e9d3b4", masses=None):
    s = mujoco.MjSpec()
    s.option.timestep = 0.002
    s.option.integrator = mujoco.mjtIntegrator.mjINT_IMPLICITFAST
    s.visual.global_.offwidth, s.visual.global_.offheight = 1920, 1080
    s.visual.headlight.ambient[:] = [.42] * 3
    s.visual.headlight.diffuse[:] = [.28] * 3
    s.visual.headlight.specular[:] = [.05] * 3
    s.visual.map.znear, s.visual.map.zfar = 0.02, 30
    w = s.worldbody
    w.add_light(pos=[-.7, -1.2, 1.9], dir=[.4, .6, -1], diffuse=[.55] * 3, castshadow=False, type=mujoco.mjtLightType.mjLIGHT_DIRECTIONAL)
    m = s.add_material(name="floor", rgba=rgba(floor))
    m.reflectance = 0.04
    w.add_geom(name="floor", type=mujoco.mjtGeom.mjGEOM_PLANE, size=[4, 4, .1], material="floor", friction=[.8, .01, .001], conaffinity=3)
    for side, size, pos in ((0, [4, .02], [0, 1.3]), (1, [.02, 4], [1.9, 0]), (2, [.02, 4], [-1.9, 0])):  # back, right and left wall
        for thick, high, color in ((0, 1.6, rgba(wall)), (.02, .045, [1, 1, 1, 1])):
            w.add_geom(type=mujoco.mjtGeom.mjGEOM_BOX, size=[size[0] + thick * (side > 0), size[1] + thick * (side == 0), high], pos=[*pos, high], rgba=color, contype=0, conaffinity=0)
    w.add_geom(type=mujoco.mjtGeom.mjGEOM_CYLINDER, size=[.42, .002, 0], pos=[0, 0, 0], rgba=rgba("#f6f1e7"), contype=0, conaffinity=0)
    bodies, jnames = [], []
    foot = np.vstack([(shapes[d['bodies'][b]['shape']][0] @ mat(d['bodies'][b])[:3, :3].T + mat(d['bodies'][b])[:3, 3])[:, :2] for g in groups for b in g['bodies']]) / 1000
    half = np.minimum(np.ptp(foot, 0) / 2, .12)
    shade = w.add_body(name="shade", mocap=True)  # a soft shadow that follows the toy
    for k in range(8):
        shade.add_geom(type=mujoco.mjtGeom.mjGEOM_ELLIPSOID, size=[*(half * (.62 + .06 * k)), .0004 + .0001 * k], pos=[0, 0, .0022 + .0002 * k], rgba=[.25, .2, .2, .07], contype=0, conaffinity=0)
    low = min((shapes[d["bodies"][b]["shape"]][0] @ mat(d["bodies"][b])[:3, :3].T + mat(d["bodies"][b])[:3, 3])[:, 2].min() for g in groups for b in g["bodies"]) / 1000
    for n, g in enumerate(groups):
        parent = w if g["parent"] < 0 else bodies[g["parent"]]
        body = parent.add_body(name=f"g{n}", pos=[0, 0, -low + (.002 if walk else 0)] if g["parent"] < 0 else [0, 0, 0])
        if g["parent"] < 0 and walk:
            body.add_freejoint()
        for h in g["hinges"]:
            j = d["joints"][h]
            o, ax = j["axis"]
            kind = mujoco.mjtJoint.mjJNT_SLIDE if j["slides"] else mujoco.mjtJoint.mjJNT_HINGE
            q = body.add_joint(name=j["name"], type=kind, pos=np.array(o) / 1000, axis=ax)
            q.armature = 1e-4
            q.damping = np.array([.004, 0, 0])
            if walk:
                a = s.add_actuator(name=j["name"], trntype=mujoco.mjtTrn.mjTRN_JOINT, target=j["name"])
                a.set_to_position(kp=2.2, kv=.02)
                a.forcerange[:] = [-force, force]
                a.forcelimited = True
            jnames.append(j["name"])
        looks, grams, com, pts = {}, 0, np.zeros(3), []
        for b in g["bodies"]:
            x = d["bodies"][b]
            p, i = shapes[x["shape"]]
            M = mat(x)
            q = p @ M[:3, :3].T + M[:3, 3]
            looks.setdefault(x.get("color") or "#cccccc", []).append((q, i))
            grams += x["grams"]
            com += x["grams"] * (q.min(0) + q.max(0)) / 2
            pts.append(q)
        for c, parts in looks.items():
            at, V, F = 0, [], []
            for q, i in parts:
                V.append(q)
                F.append(i + at)
                at += len(q)
            V, F = np.vstack(V) / 1000, np.vstack(F)
            name = f"m{n}{c[1:]}"
            me = s.add_mesh(name=name)
            me.uservert, me.userface = V.ravel(), F.ravel()
            me.inertia = mujoco.mjtMeshInertia.mjMESH_INERTIA_SHELL
            ge = body.add_geom(type=mujoco.mjtGeom.mjGEOM_MESH, meshname=name, rgba=rgba(c), contype=0, conaffinity=0, mass=0)
        P = np.vstack(pts) / 1000
        size = np.maximum(np.ptp(P, 0), .01)
        body.explicitinertial = True
        body.mass = max(grams, 1) / 1000
        body.ipos = com / max(grams, 1e-6) / 1000
        body.inertia = np.maximum(body.mass / 12 * (np.sum(size ** 2) - size ** 2), 2e-7)
        if walk and P[:, 2].min() < low + .006:  # a foot: only its underside touches the floor
            sole = P[P[:, 2] < P[:, 2].min() + .01]
            me = s.add_mesh(name=f"sole{n}")
            me.uservert = sole.ravel()
            me.inertia = mujoco.mjtMeshInertia.mjMESH_INERTIA_CONVEX
            body.add_geom(type=mujoco.mjtGeom.mjGEOM_MESH, meshname=f"sole{n}", rgba=[0, 0, 0, 0], group=4, friction=[.8, .01, .001], mass=0)
        if walk:  # everything can rest on the floor, for sitting and lying down
            me = s.add_mesh(name=f"hull{n}")
            me.uservert = P[:: max(1, len(P) // 4000)].ravel()
            me.inertia = mujoco.mjtMeshInertia.mjMESH_INERTIA_CONVEX
            body.add_geom(type=mujoco.mjtGeom.mjGEOM_MESH, meshname=f"hull{n}", rgba=[0, 0, 0, 0], group=5, contype=2, conaffinity=0, friction=[.4, .01, .001], mass=0)
        bodies.append(body)
    return s.compile(), jnames


def mat(x):
    return np.array(x["matrix"], float).reshape(4, 4).T


def main():
    a = argparse.ArgumentParser()
    a.add_argument("model"), a.add_argument("moves"), a.add_argument("out")
    a.add_argument("--sound")
    a.add_argument("--walk", action="store_true")
    a.add_argument("--start", type=float, default=0)
    a.add_argument("--end", type=float, default=1e9)
    a.add_argument("--size", default="1280x720")
    a.add_argument("--fps", type=int, default=30)
    a.add_argument("--quick", action="store_true", help="rougher edges, for computers without a graphics card")
    a.add_argument("--still", type=float, help="save one picture at this time instead of a film")
    a.add_argument("--distance", type=float)
    a.add_argument("--azimuth", type=float, default=68)
    a.add_argument("--elevation", type=float, default=-12)
    a.add_argument("--report", action="store_true", help="only say how far it walked and whether it stayed up")
    a.add_argument("--force", type=float, default=.17, help="most the motors can do, in newton metres")
    o = a.parse_args()
    d, shapes, groups = load(o.model)
    link = json.loads((Path(o.model).parent / "joints.json").read_text())  # program joint -> [model joint, sign, offset] ...
    model, names = build(d, shapes, groups, o.walk, o.force)
    if o.quick:
        model.vis.quality.offsamples = 0
    data = mujoco.MjData(model)
    rows = list(csv.DictReader(open(o.moves)))
    T = np.array([float(r["t"]) for r in rows])
    hands = link.pop("_hands", {})  # things a person moves: model joint -> [[time, place], ...], then gone after the last one
    track = {k: np.array([float(r[k]) for r in rows]) for k in link if k in rows[0]}

    def wanted(t):
        q = dict.fromkeys(names, 0.0)
        for k, goes in link.items():
            v = np.interp(t, T, track[k])
            for j, sign, off in goes:
                slide = model.joint(j).type[0] == mujoco.mjtJoint.mjJNT_SLIDE
                q[j] = (v * sign + off) / 1000 if slide else np.radians(v * sign + off)
        for j, steps in hands.items():
            v = np.interp(t, [x[0] for x in steps], [x[1] for x in steps])
            q[j] = v / 1000 if model.joint(j).type[0] == mujoco.mjtJoint.mjJNT_SLIDE else np.radians(v)
            if t > steps[-1][0]:
                gone = model.joint(j).bodyid[0]
                model.geom_rgba[model.geom_bodyid == gone, 3] = 0
        return q

    q0 = wanted(0)
    for j, v in q0.items():
        data.joint(j).qpos[0] = v
        if o.walk:
            data.actuator(j).ctrl[0] = v
    mujoco.mj_forward(model, data)
    if o.walk:  # stand on the floor in the starting pose
        soles = [g for g in range(model.ngeom) if model.geom_group[g] == 4]
        lowest = min((data.geom_xpos[g] + (model.mesh_vert[model.mesh_vertadr[model.geom_dataid[g]]:][:model.mesh_vertnum[model.geom_dataid[g]]] @ data.geom_xmat[g].reshape(3, 3).T))[:, 2].min() for g in soles)
        data.qpos[2] -= lowest - .001
        mujoco.mj_forward(model, data)
    top = max(P[:, 2].max() for P in [shapes[x["shape"]][0] @ mat(x)[:3, :3].T + mat(x)[:3, 3] for x in d["bodies"]]) / 1000
    W, H = map(int, o.size.split("x"))
    end = min(o.end, T[-1])
    cam = mujoco.MjvCamera()
    cam.distance, cam.azimuth, cam.elevation = o.distance or top * 3.1, o.azimuth, o.elevation
    see = mujoco.MjvOption()
    see.geomgroup[4] = see.geomgroup[5] = 0
    ren = None if o.report else mujoco.Renderer(model, H, W)
    pipe = None
    if ren and o.still is None:
        cmd = ["ffmpeg", "-y", "-loglevel", "error", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", f"{W}x{H}", "-r", str(o.fps), "-i", "-"]
        if o.sound:
            cmd += ["-ss", str(o.start), "-i", o.sound, "-c:a", "aac", "-shortest"]
        pipe = subprocess.Popen(cmd + [*(["-vf", "scale=iw*3/4:-2:flags=area"] if o.quick else []), "-c:v", "libx264", "-pix_fmt", "yuv420p", "-crf", "21", "-movflags", "+faststart", o.out], stdin=subprocess.PIPE)
    look, tip, peak, frame = np.array([0, 0, top * .47]), 0, 0, 0
    t = 0.0
    while t <= end:
        q = wanted(t)
        if o.walk:
            for j, v in q.items():
                data.actuator(j).ctrl[0] = v
            for _ in range(5):
                mujoco.mj_step(model, data)
            peak = max(peak, np.abs(data.actuator_force).max())
            tip = max(tip, np.degrees(np.arccos(np.clip(data.body("g0").xmat[8], -1, 1))))
            t += .01
        else:
            for j, v in q.items():
                data.joint(j).qpos[0] = v
            mujoco.mj_forward(model, data)
            t += 1 / o.fps
        if o.walk:
            goal = np.array([data.body("g0").xpos[0], data.body("g0").xpos[1], top * .47])
            look += (goal - look) * .03
        if ren and t >= o.start and (o.still is None and (t - o.start) * o.fps >= frame or o.still is not None and t >= o.still):
            cam.lookat[:] = look
            data.mocap_pos[0][:2] = data.body("g0").xpos[:2]
            mujoco.mj_kinematics(model, data)
            ren.update_scene(data, cam, see)
            for g in range(ren.scene.ngeom):
                ren.scene.geoms[g].specular, ren.scene.geoms[g].shininess = .12, .3
            im = ren.render()
            if o.still is not None:
                import cv2
                cv2.imwrite(o.out, im[..., ::-1])
                return
            pipe.stdin.write(im.tobytes())
            frame += 1
    if pipe:
        pipe.stdin.close()
        pipe.wait()
    if o.walk:
        p = data.body("g0").xpos
        print(f"moved {-p[1] * 100:.1f} cm forward, {p[0] * 100:.1f} cm sideways; tipped at most {tip:.1f} degrees; hardest motor {peak:.3f} N.m; {'still standing' if data.body('g0').xmat[8] > .8 else 'FELL OVER'}")


if __name__ == "__main__":
    main()
