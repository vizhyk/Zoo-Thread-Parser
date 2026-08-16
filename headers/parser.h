//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#ifndef PARSER_H
#define PARSER_H

#include <regex>
#include <string_view>
#include <tuple>

using ParsedFields = std::tuple<
    std::string_view, // timestamp
    std::string_view, // animal_group
    std::string_view, // animal_name
    std::string_view  // amount_in_cents
>;

class Parser
{

public:
    Parser();
    bool parse(std::string_view line, ParsedFields& fields) const;

private:
    std::regex timestamp_regex;
    std::regex animal_group_regex;
    std::regex animal_name_regex;
    std::regex amount_regex;

    bool split(std::string_view line, ParsedFields& fields) const;
    bool validateTimestamp(std::string_view timestamp) const;
    bool validateAnimalGroup(std::string_view animal_group) const;
    bool validateAnimalName(std::string_view animal_name) const;
    bool validateAnimalRelation(std::string_view animal_group, std::string_view animal_name) const;
    bool validateAmount(std::string_view amount) const;

};

#endif //PARSER_H
