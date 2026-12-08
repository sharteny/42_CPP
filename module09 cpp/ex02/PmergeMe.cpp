#include "PmergeMe.hpp"
#include <algorithm>
#include <climits>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>


PmergeMe::PmergeMe() {}
PmergeMe::PmergeMe(const PmergeMe &other)
	: _input(other._input), _vec(other._vec), _deq(other._deq) {}
PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_input = other._input;
		_vec = other._vec;
		_deq = other._deq;
	}
	return *this;
}
PmergeMe::~PmergeMe() {}


void PmergeMe::parse(int argc, char **argv)
{
	_input.clear();
	for (int i = 1; i < argc; ++i)
	{
		std::istringstream iss(argv[i]);
		std::string token;
		while (iss >> token)
		{
			long long value = 0;
			for (std::size_t j = 0; j < token.size(); ++j)
			{
				if (token[j] < '0' || token[j] > '9')
					throw std::runtime_error("Error");
				value = value * 10 + (token[j] - '0');
				if (value > INT_MAX)
					throw std::runtime_error("Error");
			}
			_input.push_back(static_cast<int>(value));
		}
	}
	if (_input.empty())
		throw std::runtime_error("Error");
}


void PmergeMe::_fordJohnson(const std::vector<int> &key,
	std::vector<std::size_t> &order)
{
	const std::size_t m = key.size();

	order.clear();
	if (m < 2)
	{
		if (m == 1)
			order.push_back(0);
		return;
	}

	const std::size_t p = m / 2;
	std::vector<std::size_t> bigIdx, smallIdx;
	std::vector<int> bigKey;
	for (std::size_t k = 0; k < p; ++k)
	{
		std::size_t a = 2 * k, b = 2 * k + 1;
		if (key[a] >= key[b])
		{
			bigIdx.push_back(a);
			smallIdx.push_back(b);
		}
		else
		{
			bigIdx.push_back(b);
			smallIdx.push_back(a);
		}
		bigKey.push_back(key[bigIdx[k]]);
	}

	std::vector<std::size_t> ord;
	_fordJohnson(bigKey, ord);

	std::vector<std::size_t> chain;
	chain.reserve(m);
	chain.push_back(smallIdx[ord[0]]);
	for (std::size_t k = 0; k < p; ++k)
		chain.push_back(bigIdx[ord[k]]);

	const std::size_t totalB = p + (m % 2);
	std::size_t prev = 1, jp = 1, jc = 3;
	while (prev < totalB)
	{
		std::size_t upper = std::min(jc, totalB);
		for (std::size_t i = upper; i > prev; --i)
		{
			std::size_t idx;
			std::vector<std::size_t>::iterator end;
			if (i <= p)
			{
				idx = smallIdx[ord[i - 1]];
				end = std::find(chain.begin(), chain.end(), bigIdx[ord[i - 1]]);
			}
			else
			{
				idx = m - 1;
				end = chain.end();
			}
			std::size_t lo = 0, hi = static_cast<std::size_t>(end - chain.begin());
			while (lo < hi)
			{
				std::size_t mid = lo + (hi - lo) / 2;
				if (key[chain[mid]] < key[idx])
					lo = mid + 1;
				else
					hi = mid;
			}
			chain.insert(chain.begin() + lo, idx);
		}
		prev = upper;
		std::size_t jn = jc + 2 * jp;
		jp = jc;
		jc = jn;
	}
	order = chain;
}


void PmergeMe::_fordJohnson(const std::deque<int> &key,
	std::deque<std::size_t> &order)
{
	const std::size_t m = key.size();

	order.clear();
	if (m < 2)
	{
		if (m == 1)
			order.push_back(0);
		return;
	}

	const std::size_t p = m / 2;
	std::deque<std::size_t> bigIdx, smallIdx;
	std::deque<int> bigKey;
	for (std::size_t k = 0; k < p; ++k)
	{
		std::size_t a = 2 * k, b = 2 * k + 1;
		if (key[a] >= key[b])
		{
			bigIdx.push_back(a);
			smallIdx.push_back(b);
		}
		else
		{
			bigIdx.push_back(b);
			smallIdx.push_back(a);
		}
		bigKey.push_back(key[bigIdx[k]]);
	}

	std::deque<std::size_t> ord;
	_fordJohnson(bigKey, ord);

	std::deque<std::size_t> chain;
	chain.push_back(smallIdx[ord[0]]);
	for (std::size_t k = 0; k < p; ++k)
		chain.push_back(bigIdx[ord[k]]);

	const std::size_t totalB = p + (m % 2);
	std::size_t prev = 1, jp = 1, jc = 3;
	while (prev < totalB)
	{
		std::size_t upper = std::min(jc, totalB);
		for (std::size_t i = upper; i > prev; --i)
		{
			std::size_t idx;
			std::deque<std::size_t>::iterator end;
			if (i <= p)
			{
				idx = smallIdx[ord[i - 1]];
				end = std::find(chain.begin(), chain.end(), bigIdx[ord[i - 1]]);
			}
			else
			{
				idx = m - 1;
				end = chain.end();
			}
			std::size_t lo = 0, hi = static_cast<std::size_t>(end - chain.begin());
			while (lo < hi)
			{
				std::size_t mid = lo + (hi - lo) / 2;
				if (key[chain[mid]] < key[idx])
					lo = mid + 1;
				else
					hi = mid;
			}
			chain.insert(chain.begin() + lo, idx);
		}
		prev = upper;
		std::size_t jn = jc + 2 * jp;
		jp = jc;
		jc = jn;
	}
	order = chain;
}


static double nowMicroseconds()
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec * 1000000.0 + ts.tv_nsec / 1000.0;
}

double PmergeMe::_sortWithVector()
{
	double start = nowMicroseconds();

	std::vector<int> v(_input.begin(), _input.end());
	std::vector<std::size_t> order;
	_fordJohnson(v, order);
	_vec.clear();
	_vec.reserve(order.size());
	for (std::size_t i = 0; i < order.size(); ++i)
		_vec.push_back(v[order[i]]);

	return nowMicroseconds() - start;
}

double PmergeMe::_sortWithDeque()
{
	double start = nowMicroseconds();

	std::deque<int> d(_input.begin(), _input.end());
	std::deque<std::size_t> order;
	_fordJohnson(d, order);
	_deq.clear();
	for (std::size_t i = 0; i < order.size(); ++i)
		_deq.push_back(d[order[i]]);

	return nowMicroseconds() - start;
}


void PmergeMe::run()
{
	std::cout << "Before:";
	for (std::size_t i = 0; i < _input.size(); ++i)
		std::cout << " " << _input[i];
	std::cout << std::endl;

	double tVec = _sortWithVector();
	double tDeq = _sortWithDeque();

	std::cout << "After:";
	for (std::size_t i = 0; i < _vec.size(); ++i)
		std::cout << " " << _vec[i];
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::vector : " << tVec << " us" << std::endl;
	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::deque  : " << tDeq << " us" << std::endl;
}