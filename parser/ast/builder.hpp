#pragma once
#include "ast.hpp"
#include <concepts>
#include <memory>
#include <forward_list>
#include <vector>
#include "../token.hpp"
#include "expr.hpp"

namespace toy::ast
{
	class builder final
	{
	public:
		using node_ptr = std::unique_ptr<node>;
		using node_storage = std::forward_list<node_ptr>;
		using node_container = std::vector<node*>;

	public:
		builder() = default;
		~builder() = default;

		builder(const builder&) = delete;
		builder& operator=(const builder&) = delete;
		builder(builder&&) = delete;
		builder& operator=(builder&&) = delete;
	public:
		const node* root() const noexcept;
		void clear_state() noexcept;
		void make_paren();
		void make_literal(const token& value);
		void make_unary(operation op);
		void make_binary(operation op);
	private:
		template <ast_node T, typename ...Args> requires std::constructible_from<T, Args...>
		void make(Args&& ...args);
		node* extract() noexcept;
	private:
		node_storage m_nodes;
		node_container m_state;
		node* m_root{};
	};
}