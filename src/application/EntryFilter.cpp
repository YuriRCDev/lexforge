#include "EntryFilter.hpp"

#include <cctype>

namespace application
{

bool EntryFilter::accepts(std::string_view entry, const domain::DictConfig& config)
{
    if (entry.empty())
        return true;

    if (config.maxConsecutive > 0 && !checkMaxConsecutive(entry, config.maxConsecutive))
        return false;

    if (config.requireDigit   && !checkRequireDigit(entry))   return false;
    if (config.requireUpper   && !checkRequireUpper(entry))   return false;
    if (config.requireLower   && !checkRequireLower(entry))   return false;
    if (config.requireSpecial && !checkRequireSpecial(entry)) return false;

    return true;
}

bool EntryFilter::checkMaxConsecutive(std::string_view entry, uint8_t maxRun)
{
    // Scan the entry counting the current run length. As soon as a run exceeds
    // maxRun the entry is rejected. The algorithm is O(n) with no allocations.
    uint8_t run = 1;

    for (size_t i = 1; i < entry.size(); ++i)
    {
        if (entry[i] == entry[i - 1])
        {
            ++run;

            if (run > maxRun)
                return false;
        }
        else
        {
            run = 1;
        }
    }

    return true;
}

bool EntryFilter::checkRequireDigit(std::string_view entry)
{
    for (char c : entry)
        if (std::isdigit(static_cast<unsigned char>(c)))
            return true;

    return false;
}

bool EntryFilter::checkRequireUpper(std::string_view entry)
{
    for (char c : entry)
        if (std::isupper(static_cast<unsigned char>(c)))
            return true;

    return false;
}

bool EntryFilter::checkRequireLower(std::string_view entry)
{
    for (char c : entry)
        if (std::islower(static_cast<unsigned char>(c)))
            return true;

    return false;
}

bool EntryFilter::checkRequireSpecial(std::string_view entry)
{
    // A special character is any printable ASCII character that is not
    // alphanumeric. isalnum covers [0-9 A-Z a-z]; everything else in the
    // printable range qualifies.
    for (char c : entry)
    {
        const unsigned char uc = static_cast<unsigned char>(c);

        if (std::isprint(uc) && !std::isalnum(uc))
            return true;
    }

    return false;
}

} // namespace application
