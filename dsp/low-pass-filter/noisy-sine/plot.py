# import pandas as pd
# import matplotlib.pyplot as plt

# data = pd.read_csv("lpf_data.csv")

# plt.figure(figsize=(12, 6))

# plt.plot(data["Time"], data["Perfect"],
#          label="Perfect Signal",
#          linestyle="--",
#          linewidth=2)

# plt.plot(data["Time"], data["Noisy"],
#          label="Noisy Signal",
#          alpha=0.5)

# plt.plot(data["Time"], data["Filtered"],
#          label="Low Pass Filtered",
#          linewidth=2)

# plt.title("First Order Low Pass Filter Result")
# plt.xlabel("Sample Index")
# plt.ylabel("Amplitude")
# plt.legend()
# plt.grid(True)

# plt.savefig("lpf_result.png", dpi=150)
# plt.show()

import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("lpf_data.csv")

plt.figure(figsize=(12, 6))

plt.plot(data["Time"], data["Perfect"],
         label="Perfect Signal",
         linestyle="--",
         linewidth=2)

plt.plot(data["Time"], data["Noisy"],
         label="Noisy Signal",
         alpha=0.25)

plt.plot(data["Time"], data["Alpha_0_8"],
         label="alpha = 0.8")

plt.plot(data["Time"], data["Alpha_0_5"],
         label="alpha = 0.5")

plt.plot(data["Time"], data["Alpha_0_2"],
         label="alpha = 0.2")

plt.plot(data["Time"], data["Alpha_0_05"],
         label="alpha = 0.05")

plt.title("Different Alpha Comparison")
plt.xlabel("Sample Index")
plt.ylabel("Amplitude")
plt.legend()
plt.grid(True)

plt.savefig("lpf_alpha_compare.png", dpi=150)
plt.show()