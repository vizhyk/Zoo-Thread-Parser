//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#include <charconv>
#include <cstdint>
#include <system_error>

#include "../headers/parser.h"

namespace
{

constexpr std::string_view flying_animals[] =
{
    "Eagle",
    "Falcon",
    "Owl",
    "Sparrow",
    "Pigeon",
    "Parrot",
    "Crow",
    "Swan",
    "Seagull",
    "Penguin"
};

constexpr std::string_view terrestrial_animals[] =
{
    "Elephant",
    "Lion",
    "Tiger",
    "Zebra",
    "Deer",
    "Rabbit",
    "Fox",
    "Bear",
    "Wolf",
    "Giraffe"
};

constexpr std::string_view aquatic_animals[] =
{
    "Whale",
    "Dolphin",
    "Shark",
    "Goldfish",
    "Tuna",
    "Salmon",
    "Octopus",
    "Crab",
    "Jellyfish",
    "Seahorse"
};

template <std::size_t N>
bool contains(std::string_view value, const std::string_view (&values)[N]) {

    for (const std::string_view candidate : values)
    {
        if (candidate == value)
        {
            return true;
        }
    }
    return false;
}

}

Parser::Parser()
    : timestamp_regex("^[0-9]{10}$"), animal_group_regex("^(Flying|Terrestrial|Aquatic)$"),
      animal_name_regex(
          "^(Eagle|Falcon|Owl|Sparrow|Pigeon|Parrot|Crow|Swan|"
          "Seagull|Penguin|Elephant|Lion|Tiger|Zebra|Deer|Rabbit|"
          "Fox|Bear|Wolf|Giraffe|Whale|Dolphin|Shark|Goldfish|"
          "Tuna|Salmon|Octopus|Crab|Jellyfish|Seahorse)$"),
      amount_regex("^[0-9]+$")
{
}

bool Parser::parse(std::string_view line, ParsedFields& fields) const
{
    if (!split(line, fields))
    {
        return false;
    }

    const std::string_view timestamp = std::get<0>(fields);
    const std::string_view animal_group = std::get<1>(fields);
    const std::string_view animal_name = std::get<2>(fields);
    const std::string_view amount = std::get<3>(fields);

    if (!validateTimestamp(timestamp))
    {
        return false;
    }

    if (!validateAnimalGroup(animal_group))
    {
        return false;
    }

    if (!validateAnimalName(animal_name))
    {
        return false;
    }

    if (!validateAnimalRelation(animal_group, animal_name))
    {
        return false;
    }

    if (!validateAmount(amount))
    {
        return false;
    }

    return true;
}

bool Parser::split(std::string_view line, ParsedFields& fields) const
{
    const std::size_t tab1 = line.find('\t');

    if (tab1 == std::string_view::npos)
    {
        return false;
    }

    const std::size_t tab2 = line.find('\t', tab1 + 1);

    if (tab2 == std::string_view::npos)
    {
        return false;
    }

    const std::size_t tab3 = line.find('\t', tab2 + 1);

    if (tab3 == std::string_view::npos)
    {
        return false;
    }

    if (line.find('\t', tab3 + 1) != std::string_view::npos)
    {
        return false;
    }

    const std::string_view timestamp = line.substr(0,tab1);
    const std::string_view animal_group = line.substr(tab1 + 1,tab2 - tab1 - 1);
    const std::string_view animal_name = line.substr(tab2 + 1,tab3 - tab2 - 1);
    const std::string_view amount = line.substr(tab3 + 1);

    fields = std::make_tuple(timestamp, animal_group, animal_name, amount);

    return true;
}

bool Parser::validateTimestamp(std::string_view timestamp) const
{
    return std::regex_match(timestamp.begin(),timestamp.end(), timestamp_regex);
}

bool Parser::validateAnimalGroup(std::string_view animal_group) const
{
    return std::regex_match(animal_group.begin(),animal_group.end(), animal_group_regex);
}

bool Parser::validateAnimalName(std::string_view animal_name) const
{
    return std::regex_match(animal_name.begin(),animal_name.end(), animal_name_regex);
}

bool Parser::validateAnimalRelation(std::string_view animal_group, std::string_view animal_name) const
{
    if (animal_group == "Flying")
    {
        return contains(animal_name,flying_animals);
    }

    if (animal_group == "Terrestrial")
    {
        return contains(animal_name,terrestrial_animals);
    }

    if (animal_group == "Aquatic")
    {
        return contains(animal_name,aquatic_animals);
    }

    return false;
}

bool Parser::validateAmount(std::string_view amount) const
{
    if (!std::regex_match(amount.begin(),amount.end(), amount_regex))
    {
        return false;
    }

    std::int64_t value = 0;

    const auto result = std::from_chars(amount.data(),amount.data() + amount.size(),value);

    if (result.ec != std::errc{} || result.ptr != amount.data() + amount.size())
    {
        return false;
    }

    return value >= 1000 && value <= 100000;
}