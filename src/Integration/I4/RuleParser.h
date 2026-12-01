#pragma once

#include "Integration/I4/Rules.h"
#include <glaze/json/generic_fwd.hpp>

namespace Orbit::Integration::I4
{
	std::optional<Rule> ParseRule(const glz::generic_sorted::object_t &a_rule);
}
