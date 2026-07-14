import pandas as pd
import matplotlib.pyplot as plt

# 读取 FFT 结果
data = pd.read_csv('fft_data.csv')

plt.figure(figsize=(10, 5))

# 这次我们用柱状图/折线图结合来画频谱
plt.plot(data['Frequency'], data['Magnitude'], color='purple', linewidth=2)
# 把数据点用圆圈标记出来
plt.scatter(data['Frequency'], data['Magnitude'], color='red', s=20) 

# 设置图表
plt.title('FFT Spectrum Analysis')
plt.xlabel('Frequency (Hz)')
plt.ylabel('Magnitude (Amplitude)')
plt.grid(True)

# 限制 X 轴显示范围，方便看清
plt.xlim(0, 4000)

plt.savefig('fft_result.png')
print("FFT 频谱图已生成: fft_result.png")