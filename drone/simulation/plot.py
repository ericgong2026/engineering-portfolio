# Builds the simulator, runs two cases and saves tilt_rig_sim.png.
import csv, os, subprocess
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

here = os.path.dirname(os.path.abspath(__file__))
exe = os.path.join(here, "sim")
subprocess.run(["g++", "-O2", "-std=c++17", "-Imock", "sim.cpp", "-o", exe], cwd=here, check=True)

def run(**opts):
    out = subprocess.run([exe, "csv=1"] + [f"{k}={v}" for k, v in opts.items()],
                         capture_output=True, text=True, check=True).stdout.splitlines()
    rows = list(csv.DictReader(out))
    t, a = [], []
    for r in rows:
        if abs(float(r["angle"])) > 45:   # the sketch cuts the motors here
            break
        t.append(float(r["t"])); a.append(float(r["angle"]))
    return t, a

cases = [("P only (Kp 2): tips over", dict(kp=2, ki=0, kd=0)),
         ("PID (Kp 2, Ki 1, Kd 0.6): recovers from a tap at 6 s", dict(kp=2, ki=1, kd=0.6, tap=60))]
fig, axes = plt.subplots(1, 2, figsize=(10, 3.8), sharey=True, dpi=200)
for ax, (title, opts) in zip(axes, cases):
    t, a = run(**opts)
    ax.axhspan(-3, 3, color="#e9e8e4", lw=0)
    ax.plot(t, a, color="#2a78d6", lw=2)
    ax.set_xlim(0, 10); ax.set_ylim(-50, 50)
    ax.set_title(title, fontsize=10, loc="left", color="#0b0b0b")
    ax.set_xlabel("Time after arming (s)", color="#52514e")
    ax.spines[["top", "right"]].set_visible(False)
    ax.tick_params(colors="#52514e")
axes[0].set_ylabel("Beam angle (degrees)", color="#52514e")
axes[1].text(9.9, 5, "goal: within 3 degrees", ha="right", fontsize=9, color="#52514e")
fig.text(0.01, 0.01, "Simulation with estimated rig numbers. The real rig has not been built yet.", fontsize=8, color="#52514e")
fig.tight_layout(rect=(0, 0.04, 1, 1))
fig.savefig(os.path.join(here, "tilt_rig_sim.png"))
