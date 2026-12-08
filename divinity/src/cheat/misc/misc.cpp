#include "misc.h"

#include <dependencies/includes.h>

auto misc::get( )-> void
{
	if ( !global::misc::fov )
	{
		while ( true )
		{
			//auto cpointer = device->read<std::uint64_t>( device->m_base_address + 0x02408080 );
			device->write<float>( cache->m_local.localplayer().m_address + 0x02408080  + offsets::m_fov , global::misc::fov );
		}
	}
}