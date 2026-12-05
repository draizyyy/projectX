import csv
import matplotlib.pyplot as plt

rows = list(csv.DictReader(open("benchmark.csv", encoding="utf-8")))
n = [int(r["N"]) for r in rows]

series = {
    "2-3 insert": [float(r["tree_insert_ms"]) for r in rows],
    "2-3 search": [float(r["tree_search_ms"]) for r in rows],
    "2-3 remove": [float(r["tree_remove_ms"]) for r in rows],
    "set insert": [float(r["set_insert_ms"]) for r in rows],
    "set search": [float(r["set_search_ms"]) for r in rows],
    "set remove": [float(r["set_remove_ms"]) for r in rows],
}

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))
for name, ys in series.items():
    style = "-" if name.startswith("2-3") else "--"
    ax1.plot(n, ys, style, marker="o", label=name)
    ax2.plot(n, [y / nn * 1e6 for y, nn in zip(ys, n)], style, marker="o", label=name)

ax1.set_xscale("log"); ax1.set_xlabel("N"); ax1.set_ylabel("время, мс")
ax1.set_title("Суммарное время от N"); ax1.grid(alpha=0.3); ax1.legend()

ax2.set_xscale("log"); ax2.set_xlabel("N"); ax2.set_ylabel("нс на операцию")
ax2.set_title("Среднее время одной операции"); ax2.grid(alpha=0.3); ax2.legend()

fig.tight_layout()
fig.savefig("benchmark.png", dpi=150)
print("сохранено в benchmark.png")