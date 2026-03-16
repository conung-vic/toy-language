#include "lex.hpp"
#include <array>

namespace toy {

	template <typename It>
	constexpr auto is_in_range(lex::char_t c, It beg, It end) noexcept
	{
		return std::find(beg, end, c) != end;
	}

	constexpr auto is_blank(lex::char_t c) noexcept
	{
		constexpr std::array blanks { ' ', '\n', '\t', '\f', '\v', '\r', '\0'};
		return is_in_range(c, blanks.begin(), blanks.end());
	}

	constexpr auto is_operator(lex::char_t c) noexcept
	{
		constexpr std::array ops{ '+', '-', '*', '/'};
		return is_in_range(c, ops.begin(), ops.end());
	}

	constexpr auto is_digit(lex::char_t c) noexcept
	{
		return c >= '0' && c <= '9';
	}

	constexpr auto is_paren_open(lex::char_t c) noexcept
	{
		return c == '(';
	}

	constexpr auto is_paren_close(lex::char_t c) noexcept
	{
		return c == ')';
	}

	constexpr auto is_paren(lex::char_t c) noexcept
	{
		return is_paren_close(c) || is_paren_open(c);
	}

	constexpr auto is_separator(lex::char_t c) noexcept
	{
		return
			is_paren(c) ||
			is_blank(c) ||
			is_operator(c);
	}

	lex::lex() noexcept :
		m_start{ m_buffer.end()},
		m_end{m_buffer.end()}
	{
	}

	void lex::operator()(value_type input) noexcept
	{
		m_buffer = input;
		m_start = m_buffer.begin();
		m_end = m_start;
		m_preview.reset();
		skip_spaces();
	}

	token lex::next() noexcept
	{
		auto tok = peek();
		m_preview.reset();
		return tok;
	}

	const token& lex::peek() noexcept
	{
		if (m_preview)
			return *m_preview;
		
		if (!good())
			return consume(token::Eof);
		
		const auto next = peek_char();
		if (is_digit(next)) 
			return number();		

		if (is_operator(next))
			return op();

		if (is_separator(next))
			return punctuation();

		return consume(token::Error);
	}

	bool lex::good() const noexcept {
		return m_end != m_buffer.end();
	}

	lex::char_t lex::peek_char() const noexcept {
		return good() ? *m_end : char_t{};
	}

	void lex::advance() noexcept
	{
		if (good())
			++m_end;
	}

	lex::value_type lex::read_str() const noexcept
	{
		return { m_start, m_end };
	}

	void lex::skip_spaces() noexcept
	{
		while (good() && is_blank(peek_char()))
			advance();

		m_start = m_end;
	}

	const token& lex::consume(tok_kind kind) noexcept
	{
		if (kind == token::Error)
		{
			while (!is_separator(peek_char()))
				advance();
		}

		auto val = kind != token::Eof ? read_str() : value_type{};
		skip_spaces();
		m_preview.emplace(val, kind);

		return *m_preview;
	}

	const token& lex::punctuation() noexcept
	{
		const auto next = peek_char();
		advance();
		auto res = token::Error;

		switch (next)
		{
		case '(': res = token::ParenOpen; break;
		case ')': res = token::ParenClose; break;
		}

		return consume(res);
	}

	const token& lex::op() noexcept
	{
		const auto next = peek_char();
		advance();
		auto res = token::Error;

		switch (next)
		{
		case '+': res = token::Plus; break;
		case '-': res = token::Minus; break;
		case '*': res = token::Asterisk; break;
		case '/': res = token::Slash; break;
		}

		return consume(res);
	}

	const token& lex::number() noexcept
	{
		auto res = token::Number;
		while (good())
		{
			const auto next = peek_char();
			if (is_separator(next))
				break;

			advance();
			if (is_digit(next))
				continue;

			res = token::Error;
		}

		return consume(res);
	}

}