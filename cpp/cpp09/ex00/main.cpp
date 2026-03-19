#include "BitcoinExchange.hpp"

void trim(std::string &s)
{
    while (!s.empty() && isspace(s[0]))
        s.erase(0, 1);
    while (!s.empty() && isspace(s[s.size() - 1]))
        s.erase(s.size() - 1, 1);
}

int strcmp(std::string s1, std::string s2)
{
    int i = 0;
    while (s1[i] || s2[i])
    {
        if (s1[i] != s2[i])
            return 1;
        i++;
    }
    return 0;
}

int my_atoi(char s)
{
    int nb = s - '0';
    return nb;
}

int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cout << "Usage: ./btc input.txt" << std::endl;
        return 1;
    }

    Bitcoin btc;
    std::ifstream input(av[1]);
    if (!input.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }
    std::ifstream data("data.csv");
    if (!data.is_open())
    {
        std::cerr << "Error: could not open database (data.csv)." << std::endl;
        return 1;
    }

    std::string line;
    std::getline(data, line);
    while (std::getline(data, line))
    {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string date;
        double value;
        if (std::getline(ss, date, ',') && ss >> value)
            btc.add_data_to_map(date, value);
    }
    data.close();
    std::string iline;
    std::getline(input, iline);
    while (std::getline(input, iline))
    {
        if (iline.empty()) continue;

        std::stringstream ss(iline);
        std::string date, valueStr;
        
        if (!std::getline(ss, date, '|'))
        {
            std::cout << "Error: bad input => " << iline << std::endl;
            continue;
        }
        
        if (!(ss >> valueStr))
        {
            std::cout << "Error: bad input => " << iline << std::endl;
            continue;
        }

        trim(date);
        trim(valueStr);

        if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        {
            std::cout << "Error: bad input => " << date << std::endl;
            continue;
        }
        if (!strcmp(date, "2012-02-29") || !strcmp(date, "2016-02-29") || !strcmp(date, "2020-02-29") || !strcmp(date, "2024-02-29") || !strcmp(date, "2016-02-29"))
        {
            std::cout << "Error: bissextile year => " << date << std::endl;
            continue;
        }
        if (date[5] == '0' && date[6] == '2' && date[8] == '3')
        {
            std::cout << "Error: invalid day number => " << date[8] << date[9] << std::endl;
            continue;
        }
        if (date[5] == '1' && my_atoi((char)date[6]) > 2)
        {
             std::cout << "Error: invalid day number => " << date[8] << date[9] << std::endl;
             continue;
        }
        if (my_atoi((char)date[8]) >= 3)
        {
            if (my_atoi((char)date[9]) > 1)
            {
                std::cout << "Error: invalid day number => " << date[8] << date[9] << std::endl;
                continue;
            }
        }
        char* end;
        double value = std::strtod(valueStr.c_str(), &end);
        if (*end != '\0')
        {
            std::cout << "Error: invalid number => " << valueStr << std::endl;
            continue;
        }

        if (value < 0)
        {
            std::cout << "Error: not a positive number." << std::endl;
            continue;
        }
        if (value > 1000)
        {
            std::cout << "Error: too large a number." << std::endl;
            continue;
        }
        std::map<std::string, double> &dataMap = btc.getMap();
        std::map<std::string, double>::iterator it = dataMap.lower_bound(date);
        if (it == dataMap.end() || it->first != date)
        {
            if (it == dataMap.begin())
            {
                std::cout << "Error: no earlier date available for " << date << std::endl;
                continue;
            }
            --it;
        }
        double result = value * it->second;
        std::cout << date << " => " << value << " = " << result << std::endl;
    }
    input.close();
    return 0;
}