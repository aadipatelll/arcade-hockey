"""Synthesises every sound effect in assets/. Needs only the Python standard library."""

import math
import random
import struct
import wave
from pathlib import Path

RATE = 22050
ASSETS = Path(__file__).resolve().parent.parent / "assets"


def save(name, seconds, sample):
    count = int(RATE * seconds)
    fade = RATE // 200  # 5 ms fade-out avoids a click at the end.
    values = (sample(i / RATE) * min(1.0, (count - i) / fade) for i in range(count))
    frames = b"".join(struct.pack("<h", int(32000 * max(-1.0, min(1.0, v)))) for v in values)
    with wave.open(str(ASSETS / name), "wb") as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(RATE)
        out.writeframes(frames)


def tone(frequency, t):
    return math.sin(2 * math.pi * frequency * t)


def knock(frequency, decay, noise):
    def sample(t):
        crack = noise * random.uniform(-1, 1) * math.exp(-t * 220)
        return 0.8 * math.exp(-t * decay) * (tone(frequency, t) + 0.4 * tone(frequency * 2.7, t)) / 1.4 + crack
    return sample


def goal_fanfare(t):
    notes = [523.25, 659.25, 783.99, 1046.5]
    index = min(int(t / 0.11), len(notes) - 1)
    since = t - index * 0.11
    note = notes[index]
    return 0.45 * math.exp(-since * 4) * (tone(note, t) + 0.5 * tone(note * 2, t) + 0.25 * tone(note * 3, t))


def buzzer(t):
    return 0.35 * sum(tone(150 * harmonic, t) / harmonic for harmonic in (1, 3, 5, 7)) * min(1.0, t * 60)


if __name__ == "__main__":
    random.seed(1)  # Same output every run.
    ASSETS.mkdir(exist_ok=True)
    save("paddle_hit.wav", 0.14, knock(620, 38, 0.5))
    save("wall_hit.wav", 0.12, knock(240, 45, 0.3))
    save("goal.wav", 1.1, goal_fanfare)
    save("buzzer.wav", 0.9, buzzer)
