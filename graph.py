import matplotlib.pyplot as plt

#read the results file
#columns are: n  k  dijkstra_ms  astar_ms  distance  unreachable
rows = []
with open("results.txt") as f:
    next(f)  #skip the header line
    for line in f:
        parts = line.split()
        if len(parts) < 4:
            continue  # skip blank lines
        n = int(parts[0])
        k = int(parts[1])
        # a row of INF means every trial was unreachable so we leave it off the plot
        if parts[2] == "INF" or parts[3] == "INF":
            continue
        rows.append((n, k, float(parts[2]), float(parts[3])))

#one plot per k
for k in [5, 10, 20, 50]:
    # pull out the rows for this k, in order of n
    data = sorted([r for r in rows if r[1] == k])
    if not data:
        print("no data for k =", k)
        continue
    ns = [r[0] for r in data]
    dijkstra_times = [r[2] for r in data]
    astar_times = [r[3] for r in data]

    plt.figure(figsize=(7, 5))
    plt.plot(ns, dijkstra_times, marker="o", label="Dijkstra")
    plt.plot(ns, astar_times, marker="s", label="A*")
    plt.xlabel("Number of points n")
    plt.ylabel("Runtime (ms)")
    plt.title(f"Dijkstra vs. A* runtime (k = {k})")
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(f"plot_k{k}.png", dpi=150)
    plt.close()
