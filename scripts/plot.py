from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt

project_root = Path(__file__).resolve().parent.parent
tr = pd.read_csv(project_root / "transient.csv")

plt.figure(figsize=(9, 5))
plt.plot(tr["t"] * 1000, tr["u_in"], label="Входной сигнал U_in(t)", alpha=0.5)
plt.plot(tr["t"] * 1000, tr["u_c"], label="Выход с конденсатора U_C(t)", linewidth=2)

plt.title("Фильтрация высокочастотного шума в RLC-контуре")
plt.xlabel("Время, мс")
plt.ylabel("Напряжение, В")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(project_root / "result.png", dpi=150)
plt.show()
