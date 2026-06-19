#include <Windows.h>

static void apply_device( void* engine ) {
    void* fresh = 0;
    ( ( void ( * )( void*, __int32, __int32, void* ) ) *( void** ) ( *( unsigned __int8** ) *( void** ) ( ( unsigned __int8* ) engine + 0x08 ) + 0x20 ) )( *( void** ) ( ( unsigned __int8* ) engine + 0x08 ), 0, 1, &fresh );
    if ( void* old = InterlockedExchangePointer( ( void** ) ( ( unsigned __int8* ) engine + 0x10 ), fresh ) ) ( ( void ( * )( void* ) ) *( void** ) ( *( unsigned __int8** ) old + 0x10 ) )( old );
}

static __int32 on_default_device_changed( void* self, __int32 flow, __int32 role, void* ) {
    if ( ( flow | ( role ^ 1 ) ) == 0 ) { 
        apply_device( *( void** ) ( ( unsigned __int8* ) self + 0x08 ) ); 
        ( ( void ( * )( void* ) ) ( *( unsigned __int8** ) self - 0x12BBE8 ) )( *( void** ) ( ( unsigned __int8* ) self + 0x08 ) ); 
    }
    return 0;
}

static void redirected_prepare( void* engine ) {
    if ( void* old = InterlockedExchangePointer( ( void** ) ( ( unsigned __int8* ) engine + 0x20 ), 0 ) ) ( ( void ( * )( void* ) ) *( void** ) ( *( unsigned __int8** ) old + 0x10 ) )( old );
    apply_device( engine );
    if ( *( void** ) ( ( unsigned __int8* ) engine + 0x78 ) == 0 ) {
        unsigned __int8* client = ( unsigned __int8* ) ( ( void* ( * )( unsigned __int64 ) ) ( *( unsigned __int8** ) engine - 0x114F64 ) )( 0x20 );
        *( void** ) client = *( unsigned __int8** ) engine + 0x68; 
        *( void** ) ( client + 0x08 ) = engine; 
        *( __int32* ) ( client + 0x10 ) = 1; 
        *( void** ) ( client + 0x18 ) = 0; 
        *( void** ) ( ( unsigned __int8* ) engine + 0x78 ) = client;
        ( ( void ( * )( void*, void* ) ) *( void** ) ( *( unsigned __int8** ) *( void** ) ( ( unsigned __int8* ) engine + 0x08 ) + 0x30 ) )( *( void** ) ( ( unsigned __int8* ) engine + 0x08 ), client );
    }
    ( ( void ( * )( void* ) ) ( *( unsigned __int8** ) engine - 0x12CCE0 ) )( engine );
}

__int32 DllMain( void*, __int32 reason, void* ) {
    if ( reason != 1 ) return 1;
    unsigned __int8* audio = ( unsigned __int8* ) GetModuleHandleA( "CoreAudioToolbox" ); 
    DWORD access; 
    VirtualProtect( audio + 0x5F3000, 0x12D000, 0x40, &access );
    *( unsigned __int16* ) ( audio + 0x5F3B04 ) = 0x9090; 
    *( unsigned __int16* ) ( audio + 0x5F3B39 ) = 0x9090; 
    *( unsigned __int16* ) ( audio + 0x5F3F7E ) = 0x9090;
    *( void** ) ( audio + 0x71FA98 ) = ( void* ) on_default_device_changed; 
    *( unsigned __int16* ) ( audio + 0x5F5160 ) = 0xB848; 
    *( void** ) ( audio + 0x5F5162 ) = ( void* ) redirected_prepare; 
    *( unsigned __int16* ) ( audio + 0x5F516A ) = 0xE0FF;
    *( unsigned __int64* ) ( audio + 0x5F4665 ) = 0xB3894800000AF6E8; 
    return 1;
}