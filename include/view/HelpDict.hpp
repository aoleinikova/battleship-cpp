#pragma once
#include <string>

struct HelpDict {
    std::string basic;
    std::string adv;
    virtual ~HelpDict() = default;
};

struct RuHelpDict : public HelpDict {
    RuHelpDict();
};

struct EnHelpDict : public HelpDict {
    EnHelpDict();
};

struct DualHelpDict : public HelpDict {
    DualHelpDict(const HelpDict& a, const HelpDict& b);
};
