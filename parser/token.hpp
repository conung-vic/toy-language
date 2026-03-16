#pragma once
#include <cstdint>
#include <string_view>

namespace toy {
	enum class tok_kind : std::uint8_t {
		Error,
		Eof,

		Plus,
		Minus,
		Asterisk,
		Slash,
		ParenOpen,
		ParenClose,

		Number
	};

	class token final 
	{
	public:
		using value_type = std::string_view;
		using enum tok_kind;

	public:
		token() = delete;
		~token() = default;

		token(const token&) = default;
		token& operator=(const token&) = default;
		token(token&&) = default;
		token& operator=(token&&) = default;

		token(value_type val, tok_kind tag) noexcept :
			m_value{ val },
			m_tag{ tag }
		{
		}

		value_type value() const noexcept
		{
			return m_value;
		}

		tok_kind what() const noexcept
		{
			return m_tag;
		}

	private:
		value_type m_value{};
		tok_kind m_tag{};
	};
}