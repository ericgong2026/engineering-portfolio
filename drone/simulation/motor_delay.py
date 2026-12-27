# Finds how long a motor takes to change speed, from a phone recording of its sound.
# The whine of a propeller rises with motor speed, so the pitch shows the speed.
# Usage:  python3 motor_delay.py recording.wav     (needs numpy and matplotlib)
#         python3 motor_delay.py --test            (checks the method on made-up sound)
# Record one step, for example m60 then m120, with at least 1 s of steady sound on each side.
import sys, wave
import numpy as np

WIN, HOP = 0.040, 0.004        # s, length of each slice and the gap between slices
LOW, HIGH = 150, 2500          # Hz, where to look for the propeller whine
PWM_HZ = 490                   # Arduino Mega pins 9 and 10 hum at this pitch and its multiples


def load(path):
    with wave.open(path) as w:
        if w.getsampwidth() != 2:
            sys.exit("Save the recording as a 16-bit WAV file first.")
        x = np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").astype(float)
        return x[::w.getnchannels()], w.getframerate()


def slices(x, fs):
    n, hop, nfft = int(WIN * fs), int(HOP * fs), 2 ** 14
    starts = np.arange(0, len(x) - n, hop)
    f = np.fft.rfftfreq(nfft, 1 / fs)
    keep = (f >= LOW) & (f <= HIGH)
    S = np.array([np.abs(np.fft.rfft(x[s:s + n] * np.hanning(n), nfft))[keep] for s in starts])
    f = f[keep]
    hum = np.abs(f - PWM_HZ * np.round(f / PWM_HZ)) < 30
    S[:, hum] = 0                                    # ignore the hum from the Arduino
    S /= S.max(axis=1, keepdims=True) + 1e-9         # loud and quiet slices count the same
    return (starts + n / 2) / fs, f, S


def peaks(row, f, count=3):
    row, out = row.copy(), []
    for _ in range(count):
        i = int(row.argmax())
        out.append(f[i])
        row[np.abs(f - f[i]) < 40] = 0
    return out


def fit(x, fs):
    t, f, S = slices(x, fs)
    edge = t < t[0] + 0.7, t > t[-1] - 0.7
    f0s, f1s = (peaks(S[e].mean(axis=0), f) for e in edge)
    df, rows = f[1] - f[0], np.arange(len(t))

    def score(f0, f1, start, tau):
        path = f0 + (f1 - f0) * (1 - np.exp(-np.maximum(t - start, 0) / tau))
        i = np.clip(np.round((path - f[0]) / df).astype(int), 0, len(f) - 1)
        return S[rows, i].mean()

    best = (-1,)
    for f0 in f0s:
        for f1 in f1s:
            if not 1.2 < f1 / f0 < 3:                # the step has to speed the motor up
                continue
            for start in np.arange(t[0] + 0.5, t[-1] - 0.5, 0.02):
                for tau in (0.02, 0.04, 0.08, 0.16, 0.32):
                    best = max(best, (score(f0, f1, start, tau), f0, f1, start, tau))
    if best[0] < 0:
        sys.exit("No rise in pitch found. Record a bigger step, closer to the motor.")
    _, f0, f1, s0, tau0 = best
    for start in np.arange(s0 - 0.04, s0 + 0.04, 0.002):
        for tau in tau0 * np.geomspace(0.5, 2, 41):
            best = max(best, (score(f0, f1, start, tau), f0, f1, start, tau))
    flat = max(S[:, np.abs(f - g).argmin()].mean() for g in f0s + f1s)
    if best[0] < 1.1 * flat or best[4] > 0.4:        # a steady pitch fits as well, or tau is off the scale
        sys.exit("No clear step in pitch found. Record a bigger step, closer to the motor.")
    return best, (t, f, S)


def fake(tau, seed, fs=44100):
    rng = np.random.default_rng(seed)
    t = np.arange(0, 3.5, 1 / fs)
    speed = 420 + 330 * (1 - np.exp(-np.maximum(t - 1.6, 0) / tau))
    phase = 2 * np.pi * np.cumsum(speed) / fs
    x = np.sin(phase) + 0.5 * np.sin(2 * phase + 1) + 0.3 * np.sin(phase / 2)
    return x + 0.6 * np.sin(2 * np.pi * PWM_HZ * t) + rng.normal(0, 1.0, len(t)), fs


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("Usage: python3 motor_delay.py recording.wav   (or --test)")
    if sys.argv[1] == "--test":
        for tau in (0.03, 0.06, 0.10, 0.15):
            found = [fit(*fake(tau, s))[0][4] for s in range(5)]
            print(f"true {tau:.3f} s   found {min(found):.3f} to {max(found):.3f} s")
        sys.exit()
    (quality, f0, f1, start, tau), (t, f, S) = fit(*load(sys.argv[1]))
    print(f"pitch {f0:.0f} -> {f1:.0f} Hz, motor delay tau = {tau:.3f} s")
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    plt.figure(figsize=(8, 4))
    plt.pcolormesh(t, f, S.T, cmap="Greys", shading="auto")
    plt.plot(t, f0 + (f1 - f0) * (1 - np.exp(-np.maximum(t - start, 0) / tau)), "r--", lw=1.5, label="fit")
    plt.xlim(start - 0.4, start + 0.8)
    plt.xlabel("Time (s)"); plt.ylabel("Pitch (Hz)"); plt.legend(loc="upper right")
    plt.savefig("motor_delay.png", dpi=150, bbox_inches="tight")
    print("Saved motor_delay.png. The red line should sit on the dark rising line. If not, don't use the number.")
