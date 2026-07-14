import tensorflow as tf
import numpy as np
import math

# 1. 准备数据
x_values = np.random.uniform(low=0, high=2*math.pi, size=1000).astype(np.float32)
y_values = np.sin(x_values).astype(np.float32)

# 2. 建立极简模型 (适合 ESP32 跑)
model = tf.keras.Sequential([
    tf.keras.layers.Dense(16, activation='relu', input_shape=(1,)),
    tf.keras.layers.Dense(16, activation='relu'),
    tf.keras.layers.Dense(1)
])

# 3. 训练
model.compile(optimizer='adam', loss='mse')
model.fit(x_values, y_values, epochs=300, batch_size=64, verbose=0)

# 4. 关键：量化并转换为 TFLite
# 我们使用“全整数填充量化”，让模型在 ESP32 上跑得飞快
converter = tf.lite.TFLiteConverter.from_keras_model(model)
converter.optimizations = [tf.lite.Optimize.DEFAULT]
tflite_model = converter.convert()

# 5. 保存二进制文件
with open("sine_model.tflite", "wb") as f:
    f.write(tflite_model)

print(f"恭喜！模型已生成，大小约为: {len(tflite_model)} 字节")