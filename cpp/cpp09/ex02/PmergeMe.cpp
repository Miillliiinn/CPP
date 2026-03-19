#include "PmergeMe.hpp"
#include <algorithm> // OBLIGATOIRE pour std::sort et std::lower_bound
#include <iostream>

PmergeMe::PmergeMe() : vec(), pair(), _deq(), _deqPairs(){}

PmergeMe::PmergeMe(const PmergeMe &other)
{
    *this = other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        vec = other.vec;
        pair = other.pair;
        _deq = other._deq;
        _deqPairs = other._deqPairs;
    }
    return *this;
}

PmergeMe::~PmergeMe(){}

void PmergeMe::add_to_vec(int nbr)
{
    vec.push_back(nbr);
}

int PmergeMe::vec_size()
{
    return static_cast<int>(vec.size());
}

void PmergeMe::add_to_pair(int a, int b)
{
    pair.push_back(std::make_pair(a, b));
}

void PmergeMe::add_to_deqpair(int a, int b)
{
    _deqPairs.push_back(std::make_pair(a, b));
}

int PmergeMe::return_vec_index(int i)
{
    return vec[i];
}

int PmergeMe::return_deq_index(int i)
{
    return _deq[i];
}

void PmergeMe::tri_pair()
{
    for (size_t i = 0; i < pair.size(); ++i)
    {
        if (pair[i].first > pair[i].second)
            std::swap(pair[i].first, pair[i].second);
    }
}

// Helper pour le tri fusion du vecteur
void merge(std::vector<int>& left, std::vector<int>& right, std::vector<int>& result)
{
    size_t i = 0, j = 0, k = 0;
    while (i < left.size() && j < right.size())
    {
        if (left[i] <= right[j])
            result[k++] = left[i++];
        else
            result[k++] = right[j++];
    }
    while (i < left.size()) result[k++] = left[i++];
    while (j < right.size()) result[k++] = right[j++];
}

void recursivemergevector(std::vector<int>& vec)
{
    if (vec.size() <= 1) return;
    size_t mid = vec.size() / 2;
    std::vector<int> left(vec.begin(), vec.begin() + mid);
    std::vector<int> right(vec.begin() + mid, vec.end());
    recursivemergevector(left);
    recursivemergevector(right);
    merge(left, right, vec);
}

// Jacobsthal
std::vector<size_t> generateJacobsthalIndices(size_t n)
{
    std::vector<size_t> indices;
    if (n <= 1) return indices;
    std::vector<size_t> jacob;
    jacob.push_back(1); 
    jacob.push_back(3); 
    while (jacob[jacob.size() - 1] < n)
    {
        size_t next = jacob[jacob.size() - 1] + 2 * jacob[jacob.size() - 2];
        jacob.push_back(next);
    }
    size_t last_pos = 1;
    for (size_t i = 0; i < jacob.size(); ++i)
    {
        size_t end_pos = (jacob[i] > n) ? n : jacob[i];
        for (size_t j = end_pos; j > last_pos; --j)
            indices.push_back(j - 1);
        last_pos = end_pos;
    }
    return indices;
}

std::vector<int> PmergeMe::sort_full(bool hasLeftover, int leftover)
{
    tri_pair();
    std::vector<int> grands;
    std::vector<int> petits;
    for (size_t i = 0; i < pair.size(); ++i)
    {
        petits.push_back(pair[i].first);
        grands.push_back(pair[i].second);
    }

    recursivemergevector(grands);

    // Insertion b1 (le premier des petits est toujours inséré au début)
    if (!petits.empty())
    {
        grands.insert(grands.begin(), petits[0]);
    }

    // Jacobsthal pour les autres
    if (petits.size() > 1)
    {
        std::vector<size_t> indices = generateJacobsthalIndices(petits.size());
        for (size_t k = 0; k < indices.size(); ++k)
        {
            size_t idx = indices[k];
            if (idx == 0) continue; // Déjà inséré
            int val = petits[idx];
            std::vector<int>::iterator pos = std::lower_bound(grands.begin(), grands.end(), val);
            grands.insert(pos, val);
        }
    }

    if (hasLeftover)
    {
        std::vector<int>::iterator pos = std::lower_bound(grands.begin(), grands.end(), leftover);
        grands.insert(pos, leftover);
    }
    return grands;
}

// DEQUE PART
void mergedeque(std::deque<int>& left, std::deque<int>& right, std::deque<int>& result)
{
    size_t i = 0, j = 0, k = 0;
    while (i < left.size() && j < right.size())
    {
        if (left[i] <= right[j]) result[k++] = left[i++];
        else result[k++] = right[j++];
    }
    while (i < left.size()) result[k++] = left[i++];
    while (j < right.size()) result[k++] = right[j++];
}

void recursivemergedeque(std::deque<int>& deq)
{
    if (deq.size() <= 1) return;
    size_t mid = deq.size() / 2;
    std::deque<int> left(deq.begin(), deq.begin() + mid);
    std::deque<int> right(deq.begin() + mid, deq.end());
    recursivemergedeque(left);
    recursivemergedeque(right);
    mergedeque(left, right, deq);
}

std::deque<int> PmergeMe::sortDeque(bool hasLeftover, int leftover)
{
    // Note: utilisez _deqPairs si vous l'avez rempli
    std::deque<int> grands;
    std::deque<int> petits;
    for (size_t i = 0; i < pair.size(); ++i) // Utilisation de pair ici par simplicité
    {
        petits.push_back(pair[i].first);
        grands.push_back(pair[i].second);
    }

    recursivemergedeque(grands);

    if (!petits.empty())
        grands.push_front(petits[0]);

    if (petits.size() > 1)
    {
        // On peut réutiliser les mêmes indices Jacobsthal
        std::vector<size_t> indices = generateJacobsthalIndices(petits.size());
        for (size_t k = 0; k < indices.size(); ++k)
        {
            size_t idx = indices[k];
            if (idx == 0) continue;
            int val = petits[idx];
            std::deque<int>::iterator pos = std::lower_bound(grands.begin(), grands.end(), val);
            grands.insert(pos, val);
        }
    }

    if (hasLeftover)
    {
        std::deque<int>::iterator pos = std::lower_bound(grands.begin(), grands.end(), leftover);
        grands.insert(pos, leftover);
    }
    return grands;
}

void PmergeMe::print_vec()
{
    for (size_t i = 0; i < vec.size(); ++i)
        std::cout << vec[i] << (i == vec.size() - 1 ? "" : " ");
}

void PmergeMe::add_to_deq(int nbr) { _deq.push_back(nbr); }
int PmergeMe::deq_size() { return static_cast<int>(_deq.size()); }
