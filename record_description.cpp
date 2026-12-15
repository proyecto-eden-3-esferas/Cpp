#ifndef RECORD_DESCRIPTION_CPP
#define RECORD_DESCRIPTION_CPP

template <typename I, typename F>
record_description<I,F>::record_description(std::initializer_list<field_description_t> il)
: field_descriptions(il.begin(), il.end())
{};

#endif
