import pandas as pd
import matplotlib.pyplot as plt

#1.读取生成的CSV数据
data = pd.read_csv('data.csv')

#2.创建画布大小
plt.figure(figsize=(10, 5))

# 3. 画出三条线
plt.plot(data['Time'], data['Perfect'], label='Perfect Signal', linestyle='--', color='green')
plt.plot(data['Time'], data['Noisy'], label='Noisy Signal', alpha=0.5, color='red')
plt.plot(data['Time'], data['Filtered'], label='Filtered Signal (DSP)', linewidth=2, color='blue')

# 4. 添加标题和网格
plt.title('DSP Moving Average Filter Result')
plt.legend()
plt.grid(True)

# 5. 保存为图片文件
plt.savefig('result.png')
print("图表已成功保存为 result.png !")
