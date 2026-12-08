#pragma once
#include <dependencies/includes.h>

class c_cache
{
public:
    classes::c_entity              m_local { };
    std::vector<classes::c_entity> m_players { };
    std::mutex                     m_mutex { };

    auto update( ) -> bool;
    auto get( ) -> void;
};

inline std::unique_ptr<c_cache> cache = std::make_unique<c_cache>( );