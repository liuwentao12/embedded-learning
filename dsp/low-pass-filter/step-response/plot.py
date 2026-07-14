import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("lpf_step_response.csv")

plt.figure(figsize=(12, 6))

plt.plot(data["Time"], data["Input"],
         label="Input Step Signal",
         linestyle="--",
         linewidth=2)

plt.plot(data["Time"], data["Alpha_0_8"],
         label="alpha = 0.8")

plt.plot(data["Time"], data["Alpha_0_5"],
         label="alpha = 0.5")

plt.plot(data["Time"], data["Alpha_0_2"],
         label="alpha = 0.2")

plt.plot(data["Time"], data["Alpha_0_05"],
         label="alpha = 0.05")

plt.title("First Order Low Pass Filter Step Response")
plt.xlabel("Sample Index")
plt.ylabel("Amplitude")
plt.legend()
plt.grid(True)

plt.savefig("lpf_step_response.png", dpi=150)
plt.show()