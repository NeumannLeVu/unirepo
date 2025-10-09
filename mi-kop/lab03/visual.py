import matplotlib.pyplot as plt
import subprocess
import numpy as np

runs = 1000
values = 0
hist_values = []

for i in range(0, runs):
    cmd = f"./gsat2-distr/gsat2 -p 0.8 -r time -d ./aux/vyvoj.{i}.dat uf20-91/uf20-01.cnf"
    subprocess.run(cmd, shell=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    with open(f"aux/vyvoj.{i}.dat", "r") as f:
        lines = f.readlines()
        value = int(lines[0].strip().split()[-1])
        values += value
        steps = len(lines) - 1
        hist_values.append(steps)

expected_value = values / runs
print(f"Expected value: {expected_value}")

plt.hist(hist_values, bins=100, alpha=0.7, color='blue', edgecolor='black')

# fig = plt.figure(figsize=(9, 4), layout="constrained")
# axs = fig.subplots(1, 2, sharex=True, sharey=True)

# # Cumulative distributions.
# n, bins, patches = axs[0].hist(hist_values, 100, density=True, histtype="step",
#                                cumulative=True, label="Cumulative histogram")

# hist_values2 = []

# for i in range(0, runs):
#     cmd = f"./gsat2-distr/gsat2 -p 0.8 -r time -d ./aux/vyvoj.{i}.dat uf20-91/uf20-01.cnf"
#     subprocess.run(cmd, shell=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

#     with open(f"aux/vyvoj.{i}.dat", "r") as f:
#         lines2 = f.readlines()
#         value2 = int(lines2[0].strip().split()[-1])
#         values2 += value2
#         steps2 = len(lines2) - 1
#         hist_values2.append(steps)

# # Cumulative distributions.
# n, bins, patches = axs[1].hist(hist_values2, 100, density=True, histtype="step",
#                                cumulative=True, label="Cumulative histogram")


# # Label the figure.
# fig.suptitle("Cumulative distributions")
# for ax in axs:
#     ax.grid(True)
#     ax.legend()
#     ax.set_xlabel("Annual rainfall (mm)")
#     ax.set_ylabel("Probability of occurrence")
#     ax.label_outer()

plt.show()