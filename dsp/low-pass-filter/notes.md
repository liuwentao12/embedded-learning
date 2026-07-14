alpha = 0.5   很快，轻微滤波
alpha = 0.2   比较常用
alpha = 0.1   比较平滑
alpha = 0.05  很稳，但反应慢
alpha = 0.01  非常慢，适合电池电量

灵魂： filtered += alpha * (raw - filtered);