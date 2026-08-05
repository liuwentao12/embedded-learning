#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

int main()
{
    const int screenWidth = 80;

    std::vector<std::string> train = {
        "      ====        ",
        "  ___||___        ",
        " /_______/|       ",
        "|  TRAIN  ||       ",
        "'-O-----O-'        "};

    std::cout << "\033[2J";   // 清屏
    std::cout << "\033[?25l"; // 隐藏光标

    for (int x = screenWidth; x > -20; --x)
    {
        std::cout << "\033[H"; // 光标返回左上角

        for (const std::string &line : train)
        {
            if (x >= 0)
            {//string(x, ' ')，构造函数，生成x个'*'
                std::cout << std::string(x, '*') << line;
            }
            else
            {
                int removed = -x;

                if (removed < static_cast<int>(line.size()))
                    std::cout << line.substr(removed);
            }

            std::cout << '\n';
        }

        std::cout.flush();

        std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }

    std::cout << "\033[?25h"; // 恢复光标
    std::cout << '\n';

    return 0;
}