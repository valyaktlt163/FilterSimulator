import sys
from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt

project_root = Path(__file__).resolve().parent.parent
mode = sys.argv[1] if len(sys.argv) > 1 else "1"

if mode == "1":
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

if mode == "2":
    df = pd.read_csv(project_root / "step_response.csv")

    plt.figure(figsize=(9, 5))
    plt.plot(df[df["r"] == 20]["t"] * 1000, df[df["r"] == 20]["u_c"], label="R = 20 Ом")
    plt.plot(df[df["r"] == 200]["t"] * 1000, df[df["r"] == 200]["u_c"], label="R = 200 Ом")
    plt.plot(df[df["r"] == 500]["t"] * 1000, df[df["r"] == 500]["u_c"], label="R = 500 Ом")
    plt.title("Переходный процесс U_C(t)")
    plt.xlabel("Время, мс")
    plt.ylabel("Напряжение, В")
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    plt.savefig(project_root / "step.png", dpi=150)
    plt.show()

if mode == "3":
    df = pd.read_csv(project_root / "analytical.csv")

    plt.figure(figsize=(9, 5))
    plt.plot(df["t"] * 1000, df["u_exact"], label="Точное решение")
    plt.plot(df["t"] * 1000, df["u_num"], "--", label="Численное решение")
    plt.title("Сравнение с аналитикой")
    plt.xlabel("Время, мс")
    plt.ylabel("Напряжение, В")
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    plt.savefig(project_root / "analytical.png", dpi=150)
    plt.show()
