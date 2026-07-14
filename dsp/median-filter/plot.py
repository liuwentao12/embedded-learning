import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("median_data.csv")

plt.figure(figsize=(12, 6))

plt.plot(data["Time"], data["Perfect"],
         label="Perfect Signal",
         linestyle="--",
         linewidth=2)

plt.plot(data["Time"], data["Noisy"],
         label="Noisy Signal with Spikes",
         alpha=0.5)

plt.plot(data["Time"], data["Median"],
         label="Median Filtered",
         linewidth=2)

plt.title("Median Filter Result")
plt.xlabel("Sample Index")
plt.ylabel("Amplitude")
plt.legend()
plt.grid(True)

plt.savefig("median_result.png", dpi=150)
plt.show()