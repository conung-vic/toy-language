#include "builder.hpp"

namespace toy::ast
{
	template <ast_node T, typename ...Args> 
		requires std::constructible_from<T, Args...>		
	void builder::make(Args&& ...args) 
	{
		auto new_node = m_nodes.emplace_front(std::make_unique<T>(std::forward<Args>(args)...)).get();
		m_state.push_back(new_node);
		m_root = new_node;
	}

	node* builder::extract() noexcept
	{
		if (m_state.empty())
			return {};

		auto item = m_state.back();
		m_state.pop_back();
		return item;
	}

	const node* builder::root() const noexcept
	{
		return m_root;
	}

	void builder::clear_state() noexcept
	{
		m_state.clear();
	}

	void builder::make_paren()
	{
		if (auto internal = extract())
		{
			make<paren_expr>(*internal);
		}
	}

	void builder::make_literal(const token& value)
	{
		make<lit_expr>(value);
	}

	void builder::make_unary(operation op)
	{
		auto operand = extract();
		if (operand)
		{
			make<unary_expr>(*operand, op);
		}
	}

	void builder::make_binary(operation op)
	{
		auto rhs = extract();
		auto lhs = extract();
		if (lhs && rhs)
		{
			make<binary_expr>(*lhs, *rhs, op);
		}
	}

} 