/* Player-specific storage and UNFS export. Shared code owns the implementation. */
#ifndef PLAYER_NETWORK
#define PLAYER_NETWORK 1
#endif
#define PLAYER_ROM_ID "UZEPSG01"
#define PLAYER_NETWORK_MOUNT "/music/vgm/psg"
#define PLAYER_LOAD_BASE VGM_BASE_ADDR
#define PLAYER_RESERVED_TOP 512UL
#define PLAYER_WORKSPACE accum_span
#define PLAYER_MINIMUM_FILE_SIZE 64U
#define PLAYER_ROM_PATH "/UZEPSG.UZE"
