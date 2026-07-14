#include <iostream>
#include <cmath>
#include <cstdlib>

#define WINDOW_SIZE 5

class MedianFilter
{
private:
    float buffer[5];
    int index;
    int count;

public:
    MedianFilter()
    {
        index = 0;
        count = 0;

        for (int i = 0; i < 5; i++)
        {
            buffer[i] = 0;
        }
    }

    float sort_and_get_median(float *data, int len)
    {
        for (int i = 0; i < len; i++)
        {
            float key = data[i];
            int j = i - 1;
            while (j >= 0 && data[j] > key)
            {
                data[j + 1] = data[j];
                j--;
            }
            data[j + i] = key;
        }

        return data[len / 2];
    }

    float update(float raw_value)
    {
        buffer[index] = raw_value;

        index++;

        if (index >= WINDOW_SIZE)
        {
            index = 0;
        }

        if (count < WINDOW_SIZE)
        {
            count++;
        }

        float temp[WINDOW_SIZE];

        for (int i = 0; i < count; i++)
        {
            temp[i] = buffer[i];
        }

        float median_value = sort_and_get_median(temp, count);

        return median_value;
    }
};

int main()
{
    MedianFilter filter;

    for (int i = 0; i < 100; i++)
    {
        float x = 100 + 20 * sin(i * 0.1);
        float noise = rand() % 11 - 5;

        float sample = x + noise;

        if (rand() % 50 == 0)
        {
            sample += 80;
        }

        float filter_value = filter.update(sample);

        std::cout
            << x << ","
            << sample << ","
            << filter_value
            << std::endl;
    }

    return 0;
}