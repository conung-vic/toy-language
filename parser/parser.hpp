#pragma once
#include "lex.hpp"
#include "ast/builder.hpp"
#include <unordered_map>

namespace toy::ast
{
	class decl
	{

	};
}

namespace toy
{
	class parser final
	{
	public:
		using input_t = lex::value_type;

	public:
		parser() = delete;
		~parser() = default;

		parser(const parser&) = default;
		parser& operator=(const parser&) = default;
		parser(parser&&) = default;
		parser& operator=(parser&&) = default;

		explicit parser(ast::builder& builder) noexcept;
	public:
		void operator()(input_t input);

	private:
		bool good();
		void program();

		void declaration();
		void var_decl();
		void expr();

		void add_expr();
		void mul_expr();

		void unary_expr();
		void primary_expr();
		void paren_expr();
		void literal_expr();
		void id_expr();
	private:
		lex m_lexer;
		ast::builder* m_builder;
		std::unordered_map<input_t, ast::decl*> m_symTab;
	};
}