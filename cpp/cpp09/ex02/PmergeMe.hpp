#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <cstring>
#include <cstdlib>

class PmergeMe
{
  private:
	std::vector<int> vec;
  std::vector<std::pair<int, int> > pair;

  std::deque<int> _deq;
  std::deque<std::pair<int, int> > _deqPairs;

  public:
    PmergeMe();
    PmergeMe(const PmergeMe &other);
    PmergeMe& operator=(const PmergeMe &other);
    ~PmergeMe();
    void add_to_vec(int nbr);
    int vec_size();
    void add_to_pair(int a, int b);
    int return_vec_index(int i);
    void print_vec();
    void print_pairs();
    void tri_pair();
    void setupPairsVec();
    std::vector<int> get_sorted_result(bool hasLeftover, int leftover);
    std::vector<int> sort_full(bool hasLeftover, int leftover);

    void add_to_deq(int nbr);
    void add_to_deqpair(int a, int b);
    void setupPairsDeq();
    int deq_size();
    int return_deq_index(int i);
    std::deque<int> sortDeque(bool hasLeftover, int leftover);
};

#endif