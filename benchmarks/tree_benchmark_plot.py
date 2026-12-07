import csv
import matplotlib.pyplot as plt
from matplotlib.ticker import FixedLocator, FuncFormatter

with open("benchmark.csv", encoding="utf-8") as file:
    rows = list(csv.DictReader(file))

n = [int(r["N"]) for r in rows]
m = [int(r["M"]) for r in rows]

operations = {
    "insert": "Вставка",
    "search": "Поиск",
    "remove": "Удаление"
}

fig, axes = plt.subplots(
    3, 2,
    figsize=(14, 12),
    constrained_layout=True
)

for i, (operation, title) in enumerate(operations.items()):

    tree = [
        float(r[f"tree_{operation}_ms"])
        for r in rows
    ]

    std_set = [
        float(r[f"set_{operation}_ms"])
        for r in rows
    ]

    # Для поиска размер дерева постоянен
    if operation == "search":
        tree_ns = [
            t / count * 1e6
            for t, count in zip(tree, n)
        ]

        set_ns = [
            t / count * 1e6
            for t, count in zip(std_set, n)
        ]

    # Для вставки и удаления используем новые замеры
    else:
        tree_near = [
            float(r[f"tree_{operation}_near_ms"])
            for r in rows
        ]

        set_near = [
            float(r[f"set_{operation}_near_ms"])
            for r in rows
        ]

        tree_ns = [
            t / count * 1e6
            for t, count in zip(tree_near, m)
        ]

        set_ns = [
            t / count * 1e6
            for t, count in zip(set_near, m)
        ]

    # Левый график
    ax = axes[i, 0]

    ax.plot(n, tree, "-", marker="o", label="2-3 дерево")
    ax.plot(n, std_set, "--", marker="o", label="std::set")

    ax.set_xscale("log")
    ax.set_ylabel("Время, мс")
    ax.set_title(f"{title}: суммарное время")
    ax.grid(alpha=0.3)
    ax.legend()

    # Правый график
    ax = axes[i, 1]

    ax.plot(n, tree_ns, "-", marker="o", label="2-3 дерево")
    ax.plot(n, set_ns, "--", marker="o", label="std::set")

    ax.set_xscale("log")
    ax.set_ylabel("Время, нс/операцию")
    ax.set_title(f"{title}: одна операция при размере ≈ N")
    ax.grid(alpha=0.3)
    ax.legend()

# Подписи горизонтальной оси
ticks = [
    10000, 20000, 50000,
    100000, 200000, 500000,
    1000000
]

for ax in axes.flat:
    ax.xaxis.set_major_locator(FixedLocator(ticks))

    ax.xaxis.set_major_formatter(
        FuncFormatter(lambda x, pos: f"{x / 1000:g}k")
    )

axes[2, 0].set_xlabel("N")
axes[2, 1].set_xlabel("N")

repeats = rows[0]["repeats"]

fig.suptitle(
    f"Сравнение 2-3 дерева и std::set\n"
    f"Количество точек: {len(n)}, повторов: {repeats}",
    fontsize=16
)

fig.savefig("benchmark.png", dpi=200)

print("Графики сохранены в benchmark.png")

plt.show()