#pragma once
#include "util.h"
#include <exception>
#include <iostream>
#include <algorithm>

namespace{
struct Item {
    int id;
    int occurences;
};
}
void day1(){
    try {
        const auto numbers = read_text_file<int>("input/day1.txt", DelimiterType::LineDelimited);
        std::vector<Item> items; 
        for( auto number : numbers ) {
            auto it = std::find_if( items.begin(), items.end(),
                                   [number](const Item& item){
                                        return item.id == number;
                                   });
            if(it == items.end())
            {
                auto occurences = std::count(numbers.begin(), numbers.end(), number);
                items.push_back({number, static_cast<int>(occurences)});
            }
        }

        std::sort(items.begin(), items.end(),
                  [](const Item& a, const Item& b) {
                    return a.occurences > b.occurences;
                  });
        auto result = items.at(0).id * items.at(1).id * items.at(2).id;
        std::cout << "Most common: " << result << ", least common: ";
        result = (items.end() - 1)->id * (items.end() - 2)->id * (items.end() - 3)->id;
        std::cout << result << std::endl;
    } catch ( const std::exception& error ) {
        std::cerr << "Error: " << error.what() << '\n';
    }
}
