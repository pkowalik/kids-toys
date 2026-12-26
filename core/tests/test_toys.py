"""Runs every toy's real program on this computer and checks how it behaves.

    pip install pytest
    pytest core/tests
"""
import csv
import random
import re
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
TOYS = sorted(p for p in (ROOT / "toys").iterdir() if p.is_dir() and p.name[:2].isdigit())
IDS = [t.name for t in TOYS]


def header(toy):
    return next(toy.glob("firmware/*/toy.h"))


def phrases(toy):
    table = re.search(r"_PHRASES\[\] = \{(.*?)\};", header(toy).read_text(), re.S).group(1)
    return re.findall(r'"([^"]+)"', table)


def joints(toy):
    table = re.search(r"_JOINTS\[\] = \{(.*?)\};", header(toy).read_text(), re.S).group(1)
    return {m[0]: (int(m[1]), float(m[2]), float(m[3]), float(m[5])) for m in
            re.findall(r'"(\w+)",\s*(\d+),\s*(-?[\d.]+),\s*(-?[\d.]+),\s*(-?[\d.]+),\s*([\d.]+)', table)}


@pytest.fixture(scope="session")
def players(tmp_path_factory):
    made = {}
    folder = tmp_path_factory.mktemp("players")
    for toy in TOYS:
        out = folder / toy.name
        subprocess.run([ROOT / "core/pc/build.sh", f"toys/{toy.name}", out], check=True)
        made[toy.name] = out
    return made


def run(player, script, tmp_path, seed=7):
    (tmp_path / "s.txt").write_text("\n".join(script))
    r = subprocess.run([player, tmp_path / "s.txt", tmp_path / "t.csv", tmp_path / "t.wav", str(seed)], capture_output=True, text=True, timeout=120)
    assert r.returncode == 0, r.stderr
    return list(csv.DictReader(open(tmp_path / "t.csv")))


def moved(rows, names):
    return any(max(float(r[n]) for r in rows) - min(float(r[n]) for r in rows) > 2 for n in names)


@pytest.mark.parametrize("toy", TOYS, ids=IDS)
def test_every_phrase_gets_an_answer(toy, players, tmp_path):
    for p in phrases(toy):
        rows = run(players[toy.name], [f"8 hear {p}", "8.7 end"], tmp_path)
        after = [r for r in rows if float(r["t"]) >= 8]
        note = " ".join(r["note"] for r in after).replace(f"<hear {p}>", "")
        assert note.strip() or moved(after, joints(toy)) or after[-1]["asleep"] == "1", f"nothing happened after '{p}'"


@pytest.mark.parametrize("toy", TOYS, ids=IDS)
@pytest.mark.parametrize("seed", [1, 2, 3])
def test_rough_play(toy, seed, players, tmp_path):
    """Three minutes of everything at once: joints stay inside their limits and never go faster than allowed."""
    rnd = random.Random(seed)
    say = phrases(toy)
    script, t = [], 0.5
    while t < 180:
        script.append(f"{t:.2f} " + rnd.choice([f"hear {rnd.choice(say)}", "touch 0", "letgo 0", "touch 1", "loud", "lift", "down", "extra 1 90", "extra 1 0", "extra 3 1", "extra 2 50"]))
        t += rnd.choice([0.1, 0.5, 2, 6])
    rows = run(players[toy.name], script + ["185 end"], tmp_path, seed)
    J = joints(toy)
    assert J
    for name, (plug, lo, hi, fast) in J.items():
        v = [float(r[name]) for r in rows]
        assert min(v) >= lo - 0.01 and max(v) <= hi + 0.01, name
        assert max(abs(a - b) for a, b in zip(v, v[1:])) <= fast * 0.02 + 0.02, f"{name} jumped"
        us = [float(r[f"us{plug}"]) for r in rows]
        assert all(u == 0 or 500 <= u <= 2500 for u in us), name
    assert "BADCLIP" not in " ".join(r["note"] for r in rows)


@pytest.mark.parametrize("toy", TOYS, ids=IDS)
def test_falls_asleep_and_wakes_up(toy, players, tmp_path):
    word = phrases(toy)[0]
    rows = run(players[toy.name], [f"470 hear {word}", "480 end"], tmp_path)
    at = {round(float(r["t"])): r for r in rows}
    assert at[460]["asleep"] == "1"
    assert all(float(at[460][f"us{i}"]) == 0 for i in range(16)), "a motor is still on while it sleeps"
    assert at[475]["asleep"] == "0"


@pytest.mark.parametrize("toy", TOYS, ids=IDS)
def test_empty_batteries_stop_everything(toy, players, tmp_path):
    word = phrases(toy)[0]
    rows = run(players[toy.name], [f"{5 + i} volts 4.0" for i in range(6)] + [f"25 hear {word}", "26 touch 0", "40 end"], tmp_path)
    late = [r for r in rows if float(r["t"]) > 24]
    assert all(r["asleep"] == "1" for r in late)
    assert all(float(r[f"us{i}"]) == 0 for r in late for i in range(16))


@pytest.mark.parametrize("toy", TOYS, ids=IDS)
def test_never_too_loud(toy, players, tmp_path):
    import wave

    say = phrases(toy)
    run(players[toy.name], [f"{2 + 6 * i} hear {p}" for i, p in enumerate(say)] + [f"{8 + 6 * len(say)} end"], tmp_path)
    with wave.open(str(tmp_path / "t.wav")) as w:
        data = memoryview(w.readframes(w.getnframes())).cast("h")
    assert max(map(abs, data)) <= 15000  # less than half of what the speaker can do


@pytest.mark.parametrize("toy", TOYS, ids=IDS)
def test_folder_is_complete(toy):
    if not (toy / "hardware").exists():
        pytest.skip("its 3D files are still being made")
    assert (toy / "README.md").exists()
    for d in ("hardware/stl", "hardware/step", "hardware/3mf", "docs"):
        assert any((toy / d).iterdir()), d
    ino = header(toy).parent
    assert (ino / f"{ino.name}.ino").exists() and (ino / "partitions.csv").exists()


def test_owl_story_can_be_told_to_the_end(players, tmp_path):
    for first in ("the forest", "the sea"):
        for a in ("i look", "hide"):
            for b in ("i help", "sing"):
                rows = run(players["05-story-owl"], ["5 hear tell me a story", f"11 hear {first}", f"30 hear {a}", f"50 hear {b}", "68 end"], tmp_path)
                assert "The end!" in " ".join(r["note"] for r in rows), (first, a, b)


def test_puppy_learns_only_what_it_was_patted_for(players, tmp_path):
    p = players["03-puppy-trainer"]
    trick = {"sit down": "leg_bl", "lie down": "leg_fl", "shake hands": "leg_fr", "take a bow": "leg_fr"}
    for word in trick:
        rows = run(p, [f"6 hear {word}", "11 end"], tmp_path)
        assert "I don't know that one yet" in " ".join(r["note"] for r in rows)
    learned = 0
    for word in phrases(TOYS[IDS.index("03-puppy-trainer")])[:8]:
        rows = run(p, ["5 hear puppy school", "11 touch 0", f"20 hear {word}", "24 end"], tmp_path)
        text = " ".join(r["note"] for r in rows)
        assert "I learned it!" in text
        learned += "don't know that one" not in text
    assert 1 <= learned <= 2  # one trick, which may have two names


def test_simon_catches_and_praises(players, tmp_path):
    see = ["0 extra 3 1", "0 extra 2 60"]
    p = players["07-simon-robot"]
    still = " ".join(r["note"] for r in run(p, see + ["5 hear lets play", "110 end"], tmp_path))
    assert "Super statue" in still or "couldn't trick you" in still
    assert "Aha!" not in still
    busy = " ".join(r["note"] for r in run(p, see + ["0 extra 1 60", "5 hear lets play", "110 end"], tmp_path))
    assert "Aha!" in busy and ("Great moves" in busy or "Look at you go" in busy)
    dark = " ".join(r["note"] for r in run(p, ["0 extra 3 1", "0 extra 2 3", "5 hear lets play", "20 end"], tmp_path))
    assert "too dark" in dark


def test_crab_finds_the_chest_or_says_it_cannot(players, tmp_path):
    p = players["09-treasure-crab"]
    found = " ".join(r["note"] for r in run(p, ["5 hear find the treasure"] + [f"{14 + 4 * i} extra 1 {8 + 12 * i}" for i in range(8)] + ["60 end"], tmp_path))
    assert "Warmer!" in found and "We found the treasure" in found
    lost = " ".join(r["note"] for r in run(p, ["5 hear find the treasure", "60 end"], tmp_path))
    assert "Is the chest switched on" in lost


def test_picked_up_means_wheels_and_legs_stop(players, tmp_path):
    rows = run(players["09-treasure-crab"], ["5 hear dance crab", "5.6 lift", "6 hear go left", "9 end"], tmp_path)
    assert all(abs(float(r["wheel_f"])) < 1 for r in rows if float(r["t"]) > 6)
    rows = run(players["01-unicorn"], ["5 hear walk on", "7 lift", "9 end"], tmp_path)
    late = [float(r["hip_fl"]) for r in rows if float(r["t"]) > 7.8]
    assert max(late) - min(late) < 0.5


@pytest.mark.parametrize("seed", [1, 2, 3])
def test_unicorn_never_scissors_a_finger(seed, players, tmp_path):
    """The front and back hoof on one side must stay apart: neither may swing more than 25 mm toward the other."""
    from math import radians, sin

    say = phrases(TOYS[IDS.index("01-unicorn")])
    rnd = random.Random(seed)
    script = [f"{2 + 1.7 * i:.1f} " + rnd.choice([f"hear {rnd.choice(say)}", "touch 0", "loud"]) for i in range(80)]
    for r in run(players["01-unicorn"], script + ["142 end"], tmp_path, seed):
        for leg, toward in (("fl", -1), ("fr", -1), ("bl", 1), ("br", 1)):
            h, k = radians(float(r[f"hip_{leg}"])), radians(float(r[f"knee_{leg}"]))
            assert toward * (56 * sin(h) + 58 * sin(h + k)) <= 25, (r["t"], leg)


@pytest.mark.parametrize("toy", TOYS, ids=IDS)
def test_motors_rest_most_of_the_time(toy, players, tmp_path):
    """Left alone, no motor may stay on for long: a jammed one would get hot."""
    rows = run(players[toy.name], ["200 end"], tmp_path)
    for i in range(16):
        on = longest = 0
        for r in rows:
            on = on + 1 if float(r[f"us{i}"]) > 0 else 0
            longest = max(longest, on)
        assert longest * 0.02 < 16, f"plug {i} stayed on for {longest * 0.02:.0f} s"


def moving(rows, names, since):
    late = [r for r in rows if float(r["t"]) > since]
    return max(max(float(r[n]) for r in late) - min(float(r[n]) for r in late) for n in names)


def test_motion_board_may_sit_any_way_round(players, tmp_path):
    """It learns which way is up, stops dead when tipped, and stays off in the hand whatever it hears."""
    p, legs = players["04-stompy-dinosaur"], ["hip_l", "hip_r", "foot_l", "foot_r", "jaw", "tail"]
    say = phrases(TOYS[IDS.index("04-stompy-dinosaur")])
    walk = next(x for x in say if "walk" in x)
    for up, tipped in (("0 1 0", "0 .7 .7"), ("0 0 1", "1 0 0"), ("-1 0 0", "0 0 1")):
        rows = run(p, [f"0 feel {up}", f"6 hear {walk}", "20 end"], tmp_path)
        assert moving(rows, legs[:4], 6) > 5
        rows = run(p, [f"0 feel {up}", f"6 hear {walk}", f"8 feel {tipped}", f"9 hear {walk}", "10 loud", "11 touch 0", "20 end"], tmp_path)
        assert moving(rows, legs, 8.6) < 0.01
        assert all(float(r[f"us{i}"]) == 0 for r in rows if float(r["t"]) > 8.6 for i in range(6))
        rows = run(p, [f"0 feel {up}", f"8 feel {tipped}", f"12 feel {up}", f"16 hear {walk}", "22 end"], tmp_path)
        assert moving(rows, legs[:4], 16) > 5


def test_carried_level_counts_as_held(players, tmp_path):
    """Carried about without tipping it: the shaking gives it away while its motors rest."""
    shake = [f"{8 + 0.1 * i:.2f} feel 0 {0.15 * (-1) ** (i // 2)} 1" for i in range(30)]
    rows = run(players["09-treasure-crab"], ["0 feel 0 0 1", *shake, "10.5 hear go left", "11 end"], tmp_path)
    assert moving(rows, ["wheel_f", "wheel_b"], 10.4) < 0.01


def test_crab_stays_put_without_motion_board(players, tmp_path):
    rows = run(players["09-treasure-crab"], ["0 nosensor", "5 hear go left", "8 hear dance crab", "14 end"], tmp_path)
    assert moving(rows, ["wheel_f", "wheel_b"], 0) < 0.01
