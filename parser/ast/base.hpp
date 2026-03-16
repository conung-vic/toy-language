#pragma once
#include <cstdint>

namespace toy::ast
{
	enum class node_kind : std::uint8_t {
		List,

		LiteralExpr,
		IdExpr,
		ParenExpr,
		UnaryExpr,
		BinaryExpr,

		VarDecl
	};

	class node
	{
	public:
		using enum node_kind;
	public:
		node() = delete;
		virtual ~node() = default;

		node(const node&) = delete;
		node& operator=(const node&) = delete;
		node(node&&) = delete;
		node& operator=(node&&) = delete;

		explicit node(node_kind kind) noexcept:
			m_kind { kind }
		{ }

	public:
		node_kind what() const noexcept
		{
			return m_kind;
		}

	private:
		node_kind m_kind;
	};
}