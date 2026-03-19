#include "PmergeMe.hpp"

bool	isValidNumber(const std::string &s)
{
	if (s.empty())
		return (false);
    size_t i = 0;
    if (s[0] == '-' || s[0] == '+')
    {
        i++;
    }
	while(i < s.size())
	{
		if (!std::isdigit(s[i]))
			return (false);
        i++;
	}
	return (true);
}
int strlen(char *s)
{
    int i = 0;
    while(s[i])
        i++;
    return i;
}

char atoicheck(char *s)
{
    long long int nb = 0;
    int i = 0;
    int min = 0;
    while (s[i])
    {
        if (s[i] == '-')
            min = 1;
        else
            nb = ((nb * 10) + (s[i] - '0'));
        i++;
    }
    if (nb > 2147483647 && min == 0)
        return 'N';
    else if (nb > 2147483648 && min == 1)
        return 'N';
    return 'O';
}

int main(int ac, char **av)
{
    if (ac < 2)
    {
        std::cerr << "Error: Usage ./PmergeMe <numbers...>" << std::endl;
        return (1);
    }
    for (int i = 1; i < ac; ++i)
    {
        if (std::strlen(av[i]) > 11)
        {
            std::cerr << "Error: invalid number" << std::endl;  
            return (1);
        }
        if (atoicheck(av[i]) == 'N')
        {
            std::cerr << "Error: invalid number" << std::endl;
            return (1);
        }
    } 
    PmergeMe PM;
    for (int i = 1; i < ac; ++i)
    {
        std::string arg = av[i];
        std::stringstream ss(arg);
        std::string token;
        while (std::getline(ss, token, ' ')) 
        {
            if (token.empty()) continue;
            if (!isValidNumber(token))
            {
                std::cerr << "Error: invalid number -> " << token << std::endl;
                return (1);
            }
            PM.add_to_vec(std::atoi(token.c_str()));
            PM.add_to_deq(std::atoi(token.c_str()));
        }
    }
    size_t vSize = static_cast<size_t>(PM.vec_size());
    if (vSize == 0) return (0);

    std::cout << "Before: ";
    PM.print_vec();
    std::clock_t vStart = std::clock();
    size_t i = 0;
    for (; i + 1 < vSize; i += 2)
        PM.add_to_pair(PM.return_vec_index(i), PM.return_vec_index(i + 1));
    
    bool vHasLeftover = (i < vSize);
    int vLeftoverVal = vHasLeftover ? PM.return_vec_index(i) : 0;
    std::vector<int> vSorted = PM.sort_full(vHasLeftover, vLeftoverVal);
    std::clock_t vEnd = std::clock();
    double vDuration = static_cast<double>(vEnd - vStart) * 1000000 / CLOCKS_PER_SEC;
    size_t dSize = static_cast<size_t>(PM.deq_size());
    std::clock_t dStart = std::clock();
    size_t j = 0;
    for (; j + 1 < dSize; j += 2)
        PM.add_to_deqpair(PM.return_deq_index(j), PM.return_deq_index(j + 1));
    bool dHasLeftover = (j < dSize);
    int dLeftoverVal = dHasLeftover ? PM.return_deq_index(j) : 0;
    std::deque<int> dSorted = PM.sortDeque(dHasLeftover, dLeftoverVal);
    std::clock_t dEnd = std::clock();
    double dDuration = static_cast<double>(dEnd - dStart) * 1000000 / CLOCKS_PER_SEC;
    std::cout << "\nAfter:  ";
    for (size_t idx = 0; idx < vSorted.size(); ++idx)
    {
        std::cout << vSorted[idx] << (idx == vSorted.size() - 1 ? "" : " ");
    }
    std::cout << std::endl;

    std::cout << "Time to process a range of " << vSize 
              << " elements with std::vector : " << std::fixed << std::setprecision(5) 
              << vDuration << " us" << std::endl;
    
    std::cout << "Time to process a range of " << dSize 
              << " elements with std::deque  : " << std::fixed << std::setprecision(5) 
              << dDuration << " us" << std::endl;
    return (0);
}

// int main(int ac, char **av)
// {
//     if (ac < 2)
//     {
//         std::cerr << "Error: Usage ./PmergeMe <numbers...>" << std::endl;
//         return (1);
//     }
//     for(int i = 1; i < ac; ++i)
//     {
//         if (strlen(av[i]) > 11)
//         {
//             std::cerr << "Error: invalid number" << std::endl;  
//             return (1);
//         }
//         if (atoicheck(av[i]) == 'N')
//         {
//             std::cerr << "Error: invalid number" << std::endl;
//             return (1);
//         }
//     } 
//     PmergeMe PM;
//     for (int i = 1; i < ac; ++i)
//     {
//         std::string arg = av[i];
//         std::stringstream ss(arg);
//         std::string token;
//         while (std::getline(ss, token, ' ')) 
//         {
//             if (token.empty()) continue;
//             if (!isValidNumber(token))
//             {
//                 std::cerr << "Error: invalid number -> " << token << std::endl;
//                 return (1);
//             }
//             PM.add_to_vec(std::atoi(token.c_str()));
//             PM.add_to_deq(std::atoi(token.c_str()));
//         }
//     }
//     if (PM.vec_size() == 0) return (0);
//     std::cout << "Before: ";
//     PM.print_vec();
//     auto vStart = std::chrono::high_resolution_clock::now();
//     // prep des paires
//     size_t i = 0;
//     for (; i + 1 < PM.vec_size(); i += 2)
//         PM.add_to_pair(PM.return_vec_index(i), PM.return_vec_index(i + 1));
//     bool vHasLeftover = (i < PM.vec_size());
//     int vLeftoverVal = vHasLeftover ? PM.return_vec_index(i) : 0;
//     // tri
//     std::vector<int> vSorted = PM.sort_full(vHasLeftover, vLeftoverVal);
//     auto vEnd = std::chrono::high_resolution_clock::now();
//     std::chrono::duration<double, std::micro> vDuration = vEnd - vStart;
//     // deq
//     auto dStart = std::chrono::high_resolution_clock::now();
//     // prep des paires
//     size_t j = 0;
//     for (; j + 1 < PM.deq_size(); j += 2)
//         PM.add_to_deqpair(PM.return_deq_index(j), PM.return_deq_index(j + 1));
    
//     bool dHasLeftover = (j < PM.deq_size());
//     int dLeftoverVal = dHasLeftover ? PM.return_deq_index(j) : 0;
//     // tri
//     std::deque<int> dSorted = PM.sortDeque(dHasLeftover, dLeftoverVal);
//     auto dEnd = std::chrono::high_resolution_clock::now();
//     std::chrono::duration<double, std::micro> dDuration = dEnd - dStart;
//     // ok chat
//     std::cout << "\nAfter:  ";
//     for (size_t idx = 0; idx < vSorted.size(); ++idx)
//     {
//         std::cout << vSorted[idx];
//         if (idx != vSorted.size() - 1)
//             std::cout << " ";
//     }
//     std::cout << std::endl;
//     std::cout << "Time to process a range of " << PM.vec_size() 
//               << " elements with std::vector : " << std::fixed << std::setprecision(5) 
//               << vDuration.count() << " us" << std::endl;
    
//     std::cout << "Time to process a range of " << PM.deq_size() 
//               << " elements with std::deque  : " << std::fixed << std::setprecision(5) 
//               << dDuration.count() << " us" << std::endl;
//     return (0);
// }

