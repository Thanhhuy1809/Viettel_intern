import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

RUNS = [
    ("Matrix Multiplication", "TimingSimpleCPU",
     "results/timing_simple/matrix_mul_retry1/stats.txt"),

    ("Matrix Multiplication", "MinorCPU",
     "results/minor_cpu/matrix_mul/stats.txt"),

    ("Merge Sort", "TimingSimpleCPU",
     "results/timing_simple/sorting/stats.txt"),

    ("Merge Sort", "MinorCPU",
     "results/minor_cpu/sorting/stats.txt"),

    ("XOR Encryption", "TimingSimpleCPU",
     "results/timing_simple/encryption/stats.txt"),

    ("XOR Encryption", "MinorCPU",
     "results/minor_cpu/encryption/stats.txt"),
]


def read_stats(path):
    stats = {}

    pattern = re.compile(
        r"^\s*(\S+)\s+"
        r"([-+]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][-+]?\d+)?)"
    )

    with path.open("r", encoding="utf-8") as file:
        for line in file:
            match = pattern.match(line)

            if match:
                key, value = match.groups()
                stats[key] = float(value)

    return stats


def get_cache_stat(stats, cache, metric):
    prefix = (
        f"board.cache_hierarchy."
        f"{cache}-cache-0.demand{metric}"
    )

    total_key = prefix + "::total"

    if total_key in stats:
        return stats[total_key]

    for key, value in stats.items():
        if key.startswith(prefix):
            return value

    return None


def extract_metrics(stats):
    return {
        "instructions": stats.get("simInsts"),
        "cycles": stats.get(
            "board.processor.cores.core.numCycles"
        ),
        "ipc": stats.get(
            "board.processor.cores.core.ipc"
        ),
        "sim_ticks": stats.get("simTicks"),
        "sim_seconds": stats.get("simSeconds"),
        "host_seconds": stats.get("hostSeconds"),

        "l1d_accesses": get_cache_stat(
            stats, "l1d", "Accesses"
        ),
        "l1d_misses": get_cache_stat(
            stats, "l1d", "Misses"
        ),
        "l1d_miss_rate": get_cache_stat(
            stats, "l1d", "MissRate"
        ),

        "l1i_accesses": get_cache_stat(
            stats, "l1i", "Accesses"
        ),
        "l1i_misses": get_cache_stat(
            stats, "l1i", "Misses"
        ),
        "l1i_miss_rate": get_cache_stat(
            stats, "l1i", "MissRate"
        ),
    }


def main():
    results = []
    errors = []

    for benchmark, cpu, relative_path in RUNS:
        path = ROOT / relative_path

        if not path.is_file():
            errors.append(f"Missing file: {path}")
            continue

        stats = read_stats(path)
        metrics = extract_metrics(stats)

        if metrics["instructions"] is None:
            errors.append(f"Missing simInsts: {path}")

        if metrics["ipc"] is None:
            errors.append(f"Missing IPC: {path}")

        if metrics["cycles"] is None:
            errors.append(f"Missing CPU cycles: {path}")

        row = {
            "benchmark": benchmark,
            "cpu": cpu,
            **metrics,
        }

        results.append(row)

    if errors:
        print("ERROR: Some statistics could not be extracted.")
        for error in errors:
            print(" -", error)
        raise SystemExit(1)

    output_csv = ROOT / "results/performance_summary.csv"
    output_md = ROOT / "analysis/performance_comparison.md"

    output_csv.parent.mkdir(parents=True, exist_ok=True)

    fields = list(results[0].keys())

    with output_csv.open(
        "w", newline="", encoding="utf-8"
    ) as file:
        writer = csv.DictWriter(file, fieldnames=fields)
        writer.writeheader()
        writer.writerows(results)

    # Create Markdown comparison report.
    lines = [
        "# gem5 RISC-V Performance Comparison",
        "",
        "| Benchmark | CPU | Instructions | Cycles | IPC | "
        "Simulation time (s) | L1D misses | L1D miss rate |",
        "|---|---|---:|---:|---:|---:|---:|---:|",
    ]

    for row in results:
        lines.append(
            f"| {row['benchmark']} "
            f"| {row['cpu']} "
            f"| {row['instructions']:.0f} "
            f"| {row['cycles']:.0f} "
            f"| {row['ipc']:.6f} "
            f"| {row['sim_seconds']:.6f} "
            f"| {row['l1d_misses']:.0f} "
            f"| {row['l1d_miss_rate'] * 100:.4f}% |"
        )

    lines += [
        "",
        "## MinorCPU comparison",
        "",
        "| Benchmark | IPC improvement | Cycle reduction |",
        "|---|---:|---:|",
    ]

    for benchmark in ["Matrix Multiplication", "Merge Sort", "XOR Encryption"]:
        timing = next(
            r for r in results
            if r["benchmark"] == benchmark
            and r["cpu"] == "TimingSimpleCPU"
        )

        minor = next(
            r for r in results
            if r["benchmark"] == benchmark
            and r["cpu"] == "MinorCPU"
        )

        ipc_improvement = (
            (minor["ipc"] / timing["ipc"] - 1) * 100
        )

        cycle_reduction = (
            (1 - minor["cycles"] / timing["cycles"]) * 100
        )

        lines.append(
            f"| {benchmark} "
            f"| {ipc_improvement:.2f}% "
            f"| {cycle_reduction:.2f}% |"
        )

    lines += [
        "",
        "## Notes",
        "",
        "- Both CPU models use the same benchmark executable.",
        "- CPU frequency: 1 GHz.",
        "- L1 Instruction Cache: 32 KiB.",
        "- L1 Data Cache: 32 KiB.",
        "- L2 Cache: 256 KiB.",
        "- Memory: SingleChannelDDR3_1600, 512 MiB address range.",
        "- Cache miss rates are based on demand accesses.",
        "- Host execution time is the real time taken by gem5 "
        "on the host machine.",
        "",
    ]

    output_md.write_text(
        "\n".join(lines), encoding="utf-8"
    )

    print("========== ANALYSIS COMPLETED ==========")
    print(f"Total simulations analyzed: {len(results)}")
    print(f"CSV report: {output_csv}")
    print(f"Markdown report: {output_md}")

    print("\n========== PERFORMANCE SUMMARY ==========")

    for row in results:
        print(
            f"{row['benchmark']:24} "
            f"{row['cpu']:18} "
            f"IPC={row['ipc']:.6f} "
            f"Cycles={row['cycles']:.0f}"
        )


if __name__ == "__main__":
    main()
