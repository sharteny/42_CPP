#ifndef RPN_HPP
# define RPN_HPP

# include <stack>
# include <string>

class RPN
{
	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();
        
		long evaluate(const std::string &expr);

	private:
		std::stack<long> _stack;

		void _applyOperator(char op);
};

#endif