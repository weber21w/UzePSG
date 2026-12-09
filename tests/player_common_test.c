/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../player_common/vgm_metadata.h"
#include "../player_common/title_scroll.h"

static uint8_t data[768];
static uint32_t image_size;
static uint8_t read_byte(uint32_t pos){
    assert(pos < image_size);
    return data[pos];
}
static void write32(uint32_t pos, uint32_t value){
    for(uint8_t i = 0; i < 4; i++) data[pos+i] = (uint8_t)(value >> (i*8));
}
static void make_vgm(void){
    memset(data, 0, sizeof(data));
    memcpy(data, "Vgm ", 4);
    write32(0x14, 0x100 - 0x14);
    memcpy(data + 0x100, "Gd3 ", 4);
    write32(0x104, 0x100);
    uint16_t pos = 0x10c;
    const char *fields[] = {"A long title that crosses the visible field", "", "Game", "",
        "System", "", "Composer", "", "2026", "Creator", "Notes"};
    for(uint8_t field = 0; field < 11; field++){
        const char *s = fields[field];
        do{ data[pos++] = (uint8_t)*s; data[pos++] = 0; }while(*s++);
    }
    image_size = pos;
    write32(0x108, pos - 0x10c);
}
static void metadata_checks(void){
    char title[64];
    make_vgm();
    assert(VgmGd3ReadField(read_byte, 0, image_size, 0, title, sizeof(title)) == 43);
    assert(!strcmp(title, "A long title that crosses the visible field"));
    assert(VgmGd3ReadField(read_byte, 0, image_size, VGM_GD3_GAME_EN, title, 64) == 4);
    assert(!strcmp(title, "Game"));
    assert(VgmGd3ReadField(read_byte, 0, image_size, VGM_GD3_AUTHOR_EN, title, 64) == 8);
    assert(!strcmp(title, "Composer"));
    assert(VgmGd3ReadField(read_byte, 0, image_size, 0, title, 5) == 4);
    assert(!strcmp(title, "A lo"));
    assert(VgmGd3ReadField(read_byte, 0, image_size, 1, title, 64) == 0 && !title[0]);
    data[0x10c] = 0x42; data[0x10d] = 0x30;
    assert(VgmGd3ReadField(read_byte, 0, image_size, 0, title, 64) > 0 && title[0] == '?');
    title[0] = '!';
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 0) && title[0] == '!');
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 1) && !title[0]);
    for(uint32_t size = 0; size < 0x20; size++)
        assert(!VgmGd3ReadField(read_byte, 0, size, 0, title, 64));
    write32(0x14, UINT32_MAX);
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 64));
    make_vgm();
    write32(0x108, UINT32_MAX);
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 64));
    make_vgm();
    write32(0x108, image_size - 0x10c - 1);
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 64));
    assert(!VgmGd3ReadField(read_byte, UINT32_MAX-4, 32, 0, title, 64));
    make_vgm(); data[0x100] = 'X';
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 64));
    make_vgm(); data[0] = 'X';
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 64));
    make_vgm(); write32(0x108, 4); /* First field has no UTF-16 terminator. */
    assert(!VgmGd3ReadField(read_byte, 0, image_size, 0, title, 64) && !title[0]);
}
static void scroll_checks(void){
    uint8_t offset = 0, hold = PLAYER_TITLE_HOLD, tick = 0;
    for(unsigned frame = 1; frame <= 127; frame++)
        assert(!PlayerTitleAdvance(30, 18, &offset, &hold, &tick));
    assert(PlayerTitleAdvance(30, 18, &offset, &hold, &tick) && offset == 1);
    for(unsigned n = 0; n < 32 * 8; n++) PlayerTitleAdvance(30, 18, &offset, &hold, &tick);
    assert(offset == 0 && hold == 120 && tick == 0);
    for(uint8_t length = 0; length < 64; length++){
        offset = tick = 0; hold = 120;
        for(unsigned frame = 0; frame < 2000; frame++){
            PlayerTitleAdvance(length, 18, &offset, &hold, &tick);
            for(uint8_t column = 0; column < 18; column++){
                uint8_t index = PlayerTitleIndex(length, offset, column, 18);
                assert(index == PLAYER_TITLE_BLANK || index < length);
                if(length <= 18) assert(index == (column < length ? column : PLAYER_TITLE_BLANK));
            }
        }
    }
}
int main(void){
    metadata_checks();
    scroll_checks();
    puts("PASS: GD3 fields, UTF-16 font conversion, truncation, invalid bounds and shared scroll timing");
    return 0;
}
