#ifndef __AVERAGE_H__
#define __AVERAGE_H__

template<int size>
class Average
{
private:
    int arr[size];
    int pos = 0;
    bool firstLoop = true;
public:
    Average();

    void AddNumber(int num);
    int GetAvg();

    ~Average();
};

template <int size>
inline Average<size>::Average(){}

template <int size>
inline void Average<size>::AddNumber(int num)
{
    arr[pos] = num;

    pos++;
    if (pos == size)
    {
        pos = 0;
        firstLoop = false;
    }
}

template <int size>
inline int Average<size>::GetAvg()
{
    int sum = 0;
    if (!firstLoop)
    {
        for (size_t i = 0; i < size; i++)
        {
            sum += arr[i];
        }
        return sum / size;
    }
    else
    {
        if (pos == 0)
        {
            return 0;
        }
        
        for (size_t i = 0; i < pos; i++)
        {
            sum += arr[i];
        }
        return sum / pos;
    }
}

template <int size>
inline Average<size>::~Average(){}

#endif