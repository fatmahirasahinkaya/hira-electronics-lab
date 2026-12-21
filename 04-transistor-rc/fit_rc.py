# Fit V(t) = Vf * (1 - exp(-t / tau)) to the RC charging data.
# Usage: python fit_rc.py   (needs numpy, scipy, matplotlib; run from this folder)
import numpy as np
from scipy.optimize import curve_fit
import matplotlib.pyplot as plt

R_OHM = 100_000   # nominal resistor

data = np.genfromtxt("data/rc_charge.csv", delimiter=",", skip_header=1)
t = data[:, 0] / 1000.0   # seconds
v = data[:, 2]            # volts

def model(t, vf, tau):
    return vf * (1 - np.exp(-t / tau))

(vf, tau), cov = curve_fit(model, t, v, p0=[5.0, 10.0])
print(f"Vf  = {vf:.3f} V")
print(f"tau = {tau:.2f} s  (+/- {np.sqrt(cov[1, 1]):.2f})")
print(f"C   = tau / R = {tau / R_OHM * 1e6:.0f} uF")

plt.plot(t, v, "o", ms=3, label="measured (Arduino ADC)")
tt = np.linspace(0, t.max(), 300)
plt.plot(tt, model(tt, vf, tau), label=f"fit: Vf={vf:.2f} V, tau={tau:.1f} s")
plt.xlabel("time (s)"); plt.ylabel("capacitor voltage (V)")
plt.legend(); plt.grid(alpha=0.3)
plt.savefig("images/rc_charge_fit.png", dpi=130)
plt.show()
