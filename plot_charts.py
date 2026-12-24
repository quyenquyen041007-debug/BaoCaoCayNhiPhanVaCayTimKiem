"""
Ve do thi tu tep so lieu tho (result_random.csv, result_sorted.csv).

Chay:  python plot_charts.py
Dau ra: thu muc charts/
  <kichban>_<giaithuat>.png     : MOI giai thuat 1 do thi rieng (3 o: thoi gian, so phep so sanh,
                                  chieu cao), co ve CHONG duong ly thuyet da nhan hang so c.
  <kichban>_all_time_ms.png     : do thi so sanh TAT CA giai thuat (thoi gian).

Duong ly thuyet (c khop tu du lieu bang trung binh nhan cua y / f(N)):
  Random : BST, AVL, RB -> time, compare ~ c*N*log2(N) ; height ~ c*log2(N)
  Sorted : BST          -> time, compare ~ c*N^2       ; height ~ c*N
           AVL, RB      -> time, compare ~ c*N*log2(N) ; height ~ c*log2(N)
"""
import os
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

OUT_DIR = "charts"
os.makedirs(OUT_DIR, exist_ok=True)

ALGOS = [("BST", "BST", "o-", "tab:blue"),
         ("AVL", "AVL", "s-", "tab:orange"),
         ("RB", "Red-Black", "^-", "tab:green")]

METRICS = {  # hau to cot -> (nhan truc y, tieu de ngan)
    "Time_ms": ("Thời gian chèn n khóa (ms)", "Thời gian thực thi"),
    "Compare": ("Số phép so sánh khóa", "Số phép so sánh"),
    "Height": ("Chiều cao cây h", "Chiều cao cây"),
}


def theory(metric, algo, scenario):
    """Tra ve (ham f(N), nhan latex cua duong ly thuyet)."""
    if metric == "Height":
        if scenario == "sorted" and algo == "BST":
            return (lambda n: n), r"Lý thuyết $c\cdot N$"
        return (lambda n: np.log2(n)), r"Lý thuyết $c\cdot\log_2 N$"
    if scenario == "sorted" and algo == "BST":
        return (lambda n: n ** 2), r"Lý thuyết $c\cdot N^2$"
    return (lambda n: n * np.log2(n)), r"Lý thuyết $c\cdot N\log_2 N$"


def fit_c(n, y, f):
    """Hang so c sao cho y ~ c*f(N): trung binh nhan cua y/f (hop voi du lieu tren thang log)."""
    return float(np.exp(np.mean(np.log(y / f(n)))))


def series(df, algo, metric):
    """Lay (N, y), bo cac dong N/A (BST sorted voi N lon)."""
    col = f"{algo}_{metric}"
    d = df[["N", col]].dropna()
    d = d[d[col] > 0]
    return d["N"].values.astype(float), d[col].values.astype(float)


def style_axes(ax, metric, scenario):
    ax.set_xscale("log")
    # y: log cho time/compare (chenh lech nhieu bac); height log khi co BST sorted (h = N)
    if metric != "Height" or scenario == "sorted":
        ax.set_yscale("log")
    ax.set_xlabel("Kích thước bộ test N (số khóa)")
    ax.set_ylabel(METRICS[metric][0] + (" – thang log" if ax.get_yscale() == "log" else ""))
    ax.grid(True, which="both", linestyle="--", alpha=0.5)


def plot_scenario(csv_file, scenario, title):
    df = pd.read_csv(csv_file)          # "N/A" duoc doc thanh NaN

    # ---- 1) MOI GIAI THUAT 1 DO THI (3 o) ----
    for key, name, mk, color in ALGOS:
        fig, axes = plt.subplots(1, 3, figsize=(17, 4.8))
        for ax, metric in zip(axes, METRICS):
            n, y = series(df, key, metric)
            f, lab = theory(metric, key, scenario)
            c = fit_c(n, y, f)
            ax.plot(n, y, mk, color=color, label=f"Thực nghiệm – {name}")
            nn = np.logspace(np.log10(n.min()), np.log10(n.max()), 200)
            ax.plot(nn, c * f(nn), "--", color="black", label=f"{lab}, c={c:.3g}")
            style_axes(ax, metric, scenario)
            ax.set_title(METRICS[metric][1])
            ax.legend(fontsize=8)
        fig.suptitle(f"{name} – {title}", fontsize=13)
        fig.tight_layout()
        fig.savefig(f"{OUT_DIR}/{scenario}_{key.lower()}.png", dpi=150, bbox_inches="tight")
        plt.close(fig)

    # ---- 2) DO THI SO SANH TAT CA GIAI THUAT ----
    for metric in ["Time_ms","Height"]:   # chi 1 do thi so sanh chung (thoi gian) cho moi kich ban
        fig, ax = plt.subplots(figsize=(8, 5.2))
        for key, name, mk, color in ALGOS:
            n, y = series(df, key, metric)
            ax.plot(n, y, mk, color=color, label=name)
        if metric == "Height":   # duong tham chieu log2 N
            nn = np.logspace(2, 6, 100)
            ax.plot(nn, np.log2(nn), ":", color="black", label=r"$\log_2 N$")
        style_axes(ax, metric, scenario)
        ax.set_title(f"So sánh – {METRICS[metric][1]} – {title}")
        ax.legend()
        fig.savefig(f"{OUT_DIR}/{scenario}_all_{metric.lower()}.png", dpi=150, bbox_inches="tight")
        plt.close(fig)


plot_scenario("result_random.csv", "random", "dữ liệu ngẫu nhiên")
plot_scenario("result_sorted.csv", "sorted", "dữ liệu đã sắp xếp")
print(f"Da ve xong 10 bieu do trong thu muc {OUT_DIR}/")