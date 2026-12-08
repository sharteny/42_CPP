
#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <cstddef>
# include <deque>
# include <vector>

class PmergeMe
{
	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();
		void	parse(int argc, char **argv);
		void	run();

	private:
		std::vector<int>	_input;
		std::vector<int>	_vec;
		std::deque<int>		_deq;

		static void	_fordJohnson(const std::vector<int> &key,
						std::vector<std::size_t> &order);

		static void	_fordJohnson(const std::deque<int> &key,
						std::deque<std::size_t> &order);

		double	_sortWithVector();
		double	_sortWithDeque();
};

#endif