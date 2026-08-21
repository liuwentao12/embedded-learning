# 项目名，输出文件会生成 gpio.elf、gpio.bin、gpio.hex
PROJECT = gpio

# 编译产物全部输出到 build 文件夹
BUILD_DIR = build

# C语言源文件列表，本项目只有 main.c
CFILES = main.c

# 目标芯片型号 stm32f103c8t6
DEVICE = stm32f103c8t6

# libopencm3库的路径，当前Makefile上级目录下的libopencm3
OPENCM3_DIR = ../libopencm3

# 引入libopencm3工具：根据DEVICE自动生成芯片链接脚本
include $(OPENCM3_DIR)/mk/genlink-config.mk

# 引入编译链接通用规则（交叉编译、编译选项、生成elf/bin/hex）
include ../rules.mk

# genlink的构建规则，负责自动生成ld链接脚本文件
include $(OPENCM3_DIR)/mk/genlink-rules.mk
