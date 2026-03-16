#include "decl.hpp"

namespace toy::ast
{
	decl::decl(node_kind kind, const token& name) noexcept :
		node {kind},
		m_name {name}
	{ }

	const token& decl::name() const noexcept {
		return m_name;
	}

	var_decl::var_decl(const token& name, node& init) noexcept : 
		decl { node::VarDecl, name},
		m_init { &init }
	{ }



	const node& var_decl::initialiser() const noexcept
	{
		return *m_init;
	}
}