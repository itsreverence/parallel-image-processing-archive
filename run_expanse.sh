#!/bin/bash
set -e

modes=(grey blur edges all)
process_counts=(1 2 4 8)
thread_counts=(1 2 4 8)
image_paths=(test_images/astronaut_512.png test_images/astronaut_1024.png test_images/astronaut_2048.png test_images/astronaut_4096.png)
run_count=5

for image_path in "${image_paths[@]}"; do
    for mode in "${modes[@]}"; do
        echo "Starting batch: $image_path $mode"
        batch_pids=()

        # Execute sequential version of the current configuration and add job to batch
        sbatch --wait --ntasks=1 --cpus-per-task=1 ./expanse.sb "$image_path" "$mode" "$run_count" sequential &
        batch_pids+=("$!")

        for process_count in "${process_counts[@]}"; do
            for thread_count in "${thread_counts[@]}"; do
                # Execute specified parallel version of the current configuration and add job to batch
                sbatch --wait --ntasks="$process_count" --ntasks-per-node="$process_count" --cpus-per-task="$thread_count" ./expanse.sb "$image_path" "$mode" "$run_count" parallel &
                batch_pids+=("$!")
            done
        done

        # Ensure that each job in the batch is completed before the next batch is started
        batch_failed=0
        for pid in "${batch_pids[@]}"; do
            wait "$pid" || batch_failed=1
        done
        if (( batch_failed != 0 )); then
            echo "Batch failed: $image_path $mode. Check the submission output and Slurm logs before continuing." >&2
            exit 1
        fi
        echo "Finished batch: $image_path $mode"
    done
done

echo "All benchmark batches finished successfully."
