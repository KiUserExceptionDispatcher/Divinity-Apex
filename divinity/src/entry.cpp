#pragma once
#include <dependencies/includes.h>
#include <src/driver/driver.h>
#include <src/cheat/misc/misc.h>
#include "cheat/aimbot/aimbot.h"

std::int32_t main( std::int32_t argc , std::int8_t ** argv )
{
    HANDLE console_h = GetStdHandle( STD_OUTPUT_HANDLE );
    if ( console_h == INVALID_HANDLE_VALUE ) { return -1; };
    DWORD mode = 0;
    if ( !GetConsoleMode( console_h , &mode ) ) { return -1; };
    mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if ( !SetConsoleMode( console_h , mode ) ) { return -1; };
    _CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof( cfi );
    cfi.nFont = 0;
    cfi.dwFontSize.X = 5;
    cfi.dwFontSize.Y = 12;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    std::wcscpy( cfi.FaceName , L"Terminal" );
    SetCurrentConsoleFontEx( console_h , FALSE , &cfi );

    if ( !device->attach( L"r5apex_dx12.exe" ) )
    {
        logging::print( "Failed to initialize communcation" );
        return -1;
    }
    logging::print( "Initialized communcation between driver" );

    logging::print( "process located: 0x%d" , device->m_pid );
    logging::print( "base address located: 0x%llx" , device->m_base_address );
    logging::print( "cr3 located: 0x%llx" , device->m_cr3 );
    
    std::thread cache_thread([ ] { cache->get( ); });
    cache_thread.detach( );

    std::thread misc_thread( [ ] { misc::get( ); } );
    misc_thread.detach( );

    std::thread aimbot_thread( [ ] { aimbot::get( ); } );
	aimbot_thread.detach( );

    if ( !g_overlay->setup( ) ) ExitProcess( 0 );
    g_overlay->overlay( );

    std::cin.get( );
}