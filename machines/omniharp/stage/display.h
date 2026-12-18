#pragma once
#include <opxy/page_header.hpp>
namespace omniharp {
using Frame = opxy::draw::Frame<4,14,18,26,1>;
struct DisplayState { opxy::draw::PageHeader header; opxy::u32 strike; opxy::i32 age; };
}
