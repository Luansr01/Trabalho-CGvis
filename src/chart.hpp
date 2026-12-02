#pragma once

#include <iosfwd>

namespace steam {

struct Analysis;

void write_chart(std::ostream& out, const Analysis& analysis);

}  // namespace steam
