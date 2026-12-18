import argparse
from pathlib import Path

from gem5.components.boards.simple_board import SimpleBoard
from gem5.components.cachehierarchies.classic.private_l1_private_l2_cache_hierarchy import (
    PrivateL1PrivateL2CacheHierarchy,
)
from gem5.components.memory import SingleChannelDDR3_1600
from gem5.components.processors.cpu_types import CPUTypes
from gem5.components.processors.simple_processor import SimpleProcessor
from gem5.isas import ISA
from gem5.resources.resource import BinaryResource
from gem5.simulate.simulator import Simulator
from gem5.utils.requires import requires


def main():
    parser = argparse.ArgumentParser(
        description="RISC-V benchmark simulation using gem5 SE mode"
    )

    parser.add_argument(
        "--cpu",
        choices=["timing", "minor"],
        required=True,
        help="CPU model: timing or minor",
    )

    parser.add_argument(
        "--binary",
        required=True,
        help="Path to RISC-V Linux executable",
    )

    args = parser.parse_args()

    # Ensure gem5 was compiled with RISC-V support.
    requires(isa_required=ISA.RISCV)

    # Select CPU model.
    cpu_type = (
        CPUTypes.TIMING
        if args.cpu == "timing"
        else CPUTypes.MINOR
    )

    # Configure L1 and L2 caches.
    cache_hierarchy = PrivateL1PrivateL2CacheHierarchy(
        l1i_size="32KiB",
        l1d_size="32KiB",
        l2_size="256KiB",
    )

    # Configure main memory.
    memory = SingleChannelDDR3_1600(
        size="512MiB"
    )

    # Configure one RISC-V CPU core.
    processor = SimpleProcessor(
        cpu_type=cpu_type,
        num_cores=1,
        isa=ISA.RISCV,
        clk_freq="1GHz",
    )

    # Create SE-mode board.
    board = SimpleBoard(
        clk_freq="1GHz",
        processor=processor,
        memory=memory,
        cache_hierarchy=cache_hierarchy,
    )

    # Validate benchmark executable.
    binary_path = Path(args.binary).resolve()

    if not binary_path.is_file():
        raise FileNotFoundError(
            f"Benchmark executable not found: {binary_path}"
        )

    # Load RISC-V Linux benchmark.
    binary = BinaryResource(
        local_path=str(binary_path),
        architecture=ISA.RISCV,
    )

    board.set_se_binary_workload(binary)

    # Run simulation.
    simulator = Simulator(board=board)
    simulator.run()

    print("\n========== SIMULATION FINISHED ==========")
    print(f"CPU model: {args.cpu}")
    print(f"Benchmark: {binary_path.name}")
    print(f"Current tick: {simulator.get_current_tick()}")
    print(
        f"Exit cause: {simulator.get_last_exit_event_cause()}"
    )


if __name__ == "__m5_main__":
    main()
