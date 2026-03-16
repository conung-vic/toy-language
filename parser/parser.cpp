#include "parser.hpp"

namespace toy
{
	constexpr auto unary_op(tok_kind tk) noexcept
	{
		switch (tk)
		{
		case tok_kind::Plus: return ast::operation::UnaryPos;
		case tok_kind::Minus: return ast::operation::UnaryNeg;

		default: return ast::operation::Unknown;
		}
	}

	constexpr auto binary_op(tok_kind tk) noexcept
	{
		switch (tk)
		{
		case tok_kind::Plus: return ast::operation::Addition;
		case tok_kind::Minus: return ast::operation::Substraction;
		case tok_kind::Asterisk: return ast::operation::Multiplication;
		case tok_kind::Slash: return ast::operation::Division;

		default: return ast::operation::Unknown;
		}
	}

	parser::parser(ast::builder& builder) noexcept :
		m_builder{ &builder }
	{

	}

	void parser::operator()(input_t input)
	{
		m_lexer(input);
		program();
	}

	bool parser::good()
	{
		return m_lexer.peek().what() != token::Eof;
	}

	void parser::program()
	{
		expr();
		m_builder->clear_state();
	}

	void parser::expr()
	{
		add_expr();
	}

	void parser::add_expr()
	{
		mul_expr();
		for (;;)
		{
			auto&& next = m_lexer.peek();
			const auto kind = next.what();
			if (kind != token::Plus && kind != token::Minus)
				break;

			m_lexer.next();
			mul_expr();
			// std::cout << "Add expression: " << (kind == token::Plus ? "+" : "-") << "\n";
			m_builder->make_binary(binary_op(kind));
		}
	}

	void parser::mul_expr()
	{
		unary_expr();
		for (;;)
		{
			auto&& next = m_lexer.peek();
			const auto kind = next.what();
			if (kind != token::Asterisk && kind != token::Slash)
				break;

			m_lexer.next();
			unary_expr();
			//std::cout << "Mult expression: " << (kind == token::Asterisk ? "*" : "/") << "\n";
			m_builder->make_binary(binary_op(kind));
		}
	}


	void parser::unary_expr()
	{
		auto&& next = m_lexer.peek();
		const auto kind = next.what();
		if (kind != token::Plus && kind != token::Minus)
		{
			primary_expr();
			return;
		}

		m_lexer.next();
		unary_expr();

		//std::cout << "Unary expr: " << (kind == token::Plus ? "+" : "-") << "\n";
		m_builder->make_unary(unary_op(kind));
	}

	void parser::primary_expr()
	{
		auto&& next = m_lexer.peek();
		const auto kind = next.what();
		if (kind == token::ParenOpen)
		{
			paren_expr();
		}
		else if (kind == token::Number)
		{
			literal_expr();
		}
		else
		{
			//std::cout << "Error in expression: " << next.value() << "\n";
			// error
		}
	}

	void parser::paren_expr()
	{
		m_lexer.next();
		expr();
		auto close_paren = m_lexer.next();
		if (close_paren.what() != token::ParenClose)
		{
			// std::cout << "Error in Parentisis expression: " << close_paren.value() << "\n";
			// error
		}
		else
		{
			// std::cout << "Parentisis expression \n";
			m_builder->make_paren();
		}
	}

	void parser::literal_expr()
	{
		auto num = m_lexer.next();
		// std::cout << "Literal Expression: " << num.value() << "\n";
		m_builder->make_literal(num);
	}

}