#include <iostream>
#include "parser/parser.hpp"
#include "parser/ast/visitor.hpp"

class ast_printer :
    public toy::ast::visitor<ast_printer>
{
public:
    using base = toy::ast::visitor<ast_printer>;
    using child_count = std::size_t;
    using child_tracker = std::vector<child_count>;
    using size_type = child_tracker::size_type;

public:
    ast_printer() = default;
    ~ast_printer() = default;

    ast_printer(const ast_printer&) = delete;
    ast_printer& operator=(const ast_printer&) = delete;
    ast_printer(ast_printer&&) = delete;
    ast_printer&& operator=(const ast_printer&&) = delete;

    void operator()(const toy::ast::node* node)
    {
        m_indetations.clear();
        base::operator()(node);
    }
public:
    bool preview(const toy::ast::lit_expr& expr)
    {
        indent();
        std::cout << "literal '" << expr.value().value() << "'\n";
        return true;
    }

    bool preview(const toy::ast::paren_expr&)
    {
        indent();
        std::cout << "paren\n";
        m_indetations.push_back(1u);
        return true;
    }

    bool preview(const toy::ast::unary_expr& expr)
    {
        indent();
        std::cout << "unary '";
        switch (expr.op())
        {
        case toy::ast::operation::UnaryPos: std::cout << '+'; break;
        case toy::ast::operation::UnaryNeg: std::cout << '-'; break;

        default: std::cout << "Unknown"; break;
        }

        std::cout << "'\n";
        m_indetations.push_back(1u);
        return true;
    }

    bool preview(const toy::ast::binary_expr& expr)
    {
        indent();
        std::cout << "binary '";
        switch (expr.op())
        {
        case toy::ast::operation::Addition:       std::cout << '+'; break;
        case toy::ast::operation::Substraction:   std::cout << '-'; break;
        case toy::ast::operation::Multiplication: std::cout << '*'; break;
        case toy::ast::operation::Division:       std::cout << '/'; break;

        default: std::cout << "Unknown"; break;
        }

        std::cout << "'\n";
        m_indetations.push_back(2u);
        return true;
    }

private:
    void indent() 
    {
        while (!m_indetations.empty())
        {
            if (m_indetations.back())
                break;

            m_indetations.pop_back();
        }

        if (m_indetations.empty())
            return;

        auto&& last = m_indetations.back();
        --last;

        for (auto&& cur : m_indetations)
        {
            if (&cur != &last)
            {
                print_parent(cur);
                continue;
            }

            print_child(last);
        }
    }

    void print_parent(child_count count)
    {
        using namespace std::literals;
        static constexpr auto childIntent = "| "sv;
        static constexpr auto blankIntent = "  "sv;

        if (!count)
            std::cout << blankIntent;
        else
            std::cout << childIntent;
    }

    void print_child(child_count count)
    {
        using namespace std::literals;
        static constexpr auto prefix = "|-"sv;
        static constexpr auto last_prefix = "`-"sv;

        if (!count)
            std::cout << last_prefix;
        else
            std::cout << prefix;
    }
private:
    child_tracker m_indetations;
};

void echo(std::string_view input)
{
    std::cout << "input: " << input << "\n";
}

void test_lex(std::string_view input)
{
    echo(input);
    toy::lex lex;
    lex(input);
    for (;;)
    {
        auto tok = lex.next();
        switch (tok.what())
        {
        case toy::token::Eof: std::cout << "EOF \n"; return;
        case toy::token::Number : std::cout << "Number: "; break;
        case toy::token::Plus:
        case toy::token::Minus:
        case toy::token::Asterisk:
        case toy::token::Slash:
            std::cout << "Operator: "; break;
        case toy::token::ParenClose:
        case toy::token::ParenOpen:
            std::cout << "Parentesis: "; break;
        default:
            std::cout << "Error: "; break;
        }
        std::cout << "'" << tok.value() << "'\n\n\n";
    }
}

void test_parser(std::string_view input)
{
    echo(input);
    toy::ast::builder builder;
    toy::parser parser{ builder };
    parser(input);

    ast_printer{}(builder.root());
}

int main()
{
    /*test_lex("42+10");
    test_lex("47 *       65 + 7 (45 - 22) asd 44d");*/

    //test_parser("42 + 10 * 7 + (13 - 4 * 2)");

    //std::cout << "======================================\n";

    test_parser("5 * (23 + 7 - (25 * 7) + 7) - 1");

    return 0;
}
