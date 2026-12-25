#include "game_draft_support.h"
#include <stdlib.h>
#include "game_draft_signatures.h"

/* Original SCUS_942.49 0x8002C334, complete MIPS and pseudocode reviewed */
uint32 sub_8002C334(void)
{
    FUNCTION_MARKER(0x8002C334, "SCUS_942.49");
    if (r_u32(0x800896F0))
    {
        w_u16(0x8008A980, 300);
        w_u16(0x8008A990, 500);
        w_u16(0x8008A99C, 130);
        w_u16(0x8008A982, 400);
        w_u16(0x8008A98A, 400);
        w_u16(0x8008A99E, 400);
        w_u16(0x8008A9A2, 700);
        w_u16(0x8008A984, 800);
        w_u16(0x8008A986, 200);
        w_u16(0x8008A988, 600);
        w_u16(0x8008A98C, 80);
        w_u16(0x8008A98E, 200);
        w_u16(0x8008A992, 0);
        w_u16(0x8008A994, 0);
        w_u16(0x8008A996, 0);
        w_u16(0x8008A998, 0);
        w_u16(0x8008A99A, 0);
        w_u16(0x8008A9A0, 200);
        w_u16(0x8008A9A4, 1000);
        w_u16(0x8008A9A6, 600);
        w_u16(0x8008A9A8, 300);
        w_u16(0x8008A9AA, 340);
        w_u16(0x8008A9AC, 600);
        w_u16(0x8008A9AE, 340);
        w_u16(0x8008A9B0, 800);
        w_u16(0x8008A9B6, 1000);
        w_u16(0x8008A9BC, 140);
        w_u32(0x800896F0, 0);
        w_u16(0x8008A9B2, 2000);
        w_u16(0x8008A9B4, 0);
        w_u16(0x8008A9B8, 100);
        w_u16(0x8008A9BA, 0);
        w_u16(0x8008A9BE, 0);
        w_u16(0x8008A9C0, 800);
        w_u16(0x8008A9CC, 1600);
        w_u16(0x8008A9CE, 2400);
        w_u16(0x8008A9C2, 0);
        w_u16(0x8008A9C4, 0);
        w_u16(0x8008A9C6, 0);
        w_u16(0x8008A9C8, 0);
        w_u16(0x8008A9CA, 0);
        w_u16(0x8008A9D0, 800);
        w_u16(0x8008A9D2, 100);
        w_u16(0x8008A9D4, 0);
        w_u16(0x8008A9D6, 1024);
        w_u16(0x8008A9D8, 2000);
        w_u16(0x8008A9DA, 2000);
        w_u16(0x8008A9DC, 2000);
        w_u16(0x8008A9DE, 2000);
        w_u16(0x8008AA68, 0);
        w_u16(0x8008AA6A, 0);
        w_u16(0x8008AA6C, 0);
        w_u16(0x8008AA6E, 0);
        w_u16(0x8008AA70, 0);
        w_u16(0x8008AA72, 0);
        w_u16(0x8008AA74, 0);
        w_u16(0x8008AA76, 0);
        w_u16(0x8008AA78, 0);
        w_u16(0x8008AA7A, 0);
        w_u16(0x8008AA7C, 0);
        w_u16(0x8008AA7E, 0);
        w_u16(0x8008AA80, 0);
        w_u16(0x8008AA82, 0);
        w_u16(0x8008AA84, 0);
        w_u16(0x8008AA86, 1);
        w_u16(0x8008AA88, 0);
        w_u16(0x8008AA8A, 0);
        w_u16(0x8008AA8C, 0);
        w_u16(0x8008AA8E, 0);
        w_u16(0x8008AA90, 1);
        w_u16(0x8008AA92, 1);
        w_u16(0x8008AA94, 0);
        w_u16(0x8008AA96, 1);
        w_u16(0x8008AB80, 0);
        w_u16(0x8008AB9C, 90);
        w_u16(0x8008AB82, 0);
        w_u16(0x8008AB84, 0);
        w_u16(0x8008AB86, 0);
        w_u16(0x8008AB88, 0);
        w_u16(0x8008AB8A, 0);
        w_u16(0x8008AB8C, 0);
        w_u16(0x8008AB8E, 0);
        w_u16(0x8008AB90, 0);
        w_u16(0x8008AB92, 0);
        w_u16(0x8008AB94, 0);
        w_u16(0x8008AB96, 0);
        w_u16(0x8008AB98, 0);
        w_u16(0x8008AB9A, 0);
        w_u16(0x8008AB9E, 180);
        w_u16(0x8008ABA0, 0);
        w_u16(0x8008ABA2, 0);
        w_u16(0x8008ABA4, 0);
        w_u16(0x8008ABA6, 120);
        w_u16(0x8008ABA8, 160);
        w_u16(0x8008ABAA, 160);
        w_u16(0x8008ABAC, 160);
        w_u16(0x8008ABAE, 180);
        w_u32(0x8008AC50, 6000);
        w_u32(0x8008AC5C, 4600);
        w_u32(0x8008AC54, 6000);
        w_u32(0x8008AC58, 6000);
        w_u32(0x8008AC60, 5466);
        w_u32(0x8008AC70, 4363);
        w_u32(0x8008AC78, 7000);
        w_u32(0x8008AC9C, 4096);
        w_u32(0x8008AC64, 5000);
        w_u32(0x8008AC68, 10000);
        w_u32(0x8008AC6C, 6000);
        w_u32(0x8008AC74, 5000);
        w_u32(0x8008AC7C, 5000);
        w_u32(0x8008AC80, 5000);
        w_u32(0x8008AC84, 5000);
        w_u32(0x8008AC88, 5000);
        w_u32(0x8008AC8C, 5000);
        w_u32(0x8008AC90, 5000);
        w_u32(0x8008AC94, 5000);
        w_u32(0x8008AC98, 5000);
        w_u32(0x8008ACA0, 5000);
        w_u32(0x8008ACA4, 4000);
        w_u32(0x8008ACA8, 5000);
        w_u32(0x8008ACAC, 6000);
        w_u32(0x8008ABF0, 0x2000);
        w_u32(0x8008ABF4, 0x2000);
        w_u32(0x8008ABF8, 0x2000);
        w_u32(0x8008ABFC, 0x2000);
        w_u32(0x8008AC00, 0x4000);
        w_u32(0x8008AC04, 0);
        w_u32(0x8008AC08, 0x2000);
        w_u32(0x8008AC0C, 0x2000);
        w_u32(0x8008AC10, 0x2000);
        w_u32(0x8008AC14, 0x2000);
        w_u32(0x8008AC18, 0x2000);
        w_u32(0x8008AC1C, 0x2000);
        w_u32(0x8008AC20, 0x2000);
        w_u32(0x8008AC24, 0x2000);
        w_u32(0x8008AC28, 0x2000);
        w_u32(0x8008AC2C, 0x2000);
        w_u32(0x8008AC30, 0x2000);
        w_u32(0x8008AC34, 0x2000);
        w_u32(0x8008AC38, 0x2000);
        w_u32(0x8008AC3C, 0x2000);
        w_u32(0x8008AC40, 10000);
        w_u32(0x8008AC44, 0x2000);
        w_u32(0x8008AC48, 0x2000);
        w_u32(0x8008AC4C, 0x2000);
        w_u16(0x8008A760, 0);
        w_u16(0x8008A762, 0);
        w_u16(0x8008A764, 0);
        w_u16(0x8008A766, 0);
        w_u16(0x8008A768, 0);
        w_u16(0x8008A76A, 80);
        w_u16(0x8008A76C, 0);
        w_u16(0x8008A76E, 0);
        w_u16(0x8008A770, 0);
        w_u16(0x8008A772, 0);
        w_u16(0x8008A774, 0);
        w_u16(0x8008A776, 0);
        w_u16(0x8008A778, 0);
        w_u16(0x8008A77A, 0);
        w_u16(0x8008A77C, 0);
        w_u16(0x8008A77E, 0);
        w_u16(0x8008A780, 0);
        w_u16(0x8008A782, 0);
        w_u16(0x8008A784, 0);
        w_u16(0x8008A786, 0);
        w_u16(0x8008A788, 0);
        w_u16(0x8008A78A, 0);
        w_u16(0x8008A78C, 0);
        w_u16(0x8008A78E, 0);
        w_u16(0x8008AAD8, 0);
        w_u16(0x8008AADA, 0);
        w_u16(0x8008AADC, 0);
        w_u16(0x8008AADE, 0);
        w_u16(0x8008AAE0, 0);
        w_u16(0x8008AAE2, 0);
        w_u16(0x8008AAE4, 0);
        w_u16(0x8008AAE6, 0);
        w_u16(0x8008AAE8, 0);
        w_u16(0x8008AAEA, 0);
        w_u16(0x8008AAEC, 0);
        w_u16(0x8008AAEE, 0);
        w_u16(0x8008AAF0, 0);
        w_u16(0x8008AAF2, 0);
        w_u16(0x8008AAF4, 0);
        w_u16(0x8008AAF6, 0);
        w_u16(0x8008AAF8, 0);
        w_u16(0x8008AAFA, 0);
        w_u16(0x8008AAFC, 0);
        w_u16(0x8008AAFE, 0);
        w_u16(0x8008AB00, 0);
        w_u16(0x8008AB02, 0);
        w_u16(0x8008AB04, 0);
        w_u16(0x8008AB06, 0);
        w_u16(0x8008AB08, 0);
        w_u16(0x8008AB10, -2048);
        w_u16(0x8008AB16, -1600);
        w_u16(0x8008AB18, -3320);
        w_u16(0x8008AB0A, 0);
        w_u16(0x8008AB0C, 0);
        w_u16(0x8008AB0E, 0);
        w_u16(0x8008AB12, 0);
        w_u16(0x8008AB14, 0);
        w_u16(0x8008AB1A, 0);
        w_u16(0x8008AB1C, 0);
        w_u16(0x8008AB2A, -1760);
        w_u16(0x8008AB1E, 0);
        w_u16(0x8008AB20, 0);
        w_u16(0x8008AB22, 0);
        w_u16(0x8008AB24, 0);
        w_u16(0x8008AB26, 0);
        w_u16(0x8008AB28, 0);
        w_u16(0x8008AB2C, 0);
        w_u16(0x8008AB2E, 0);
        w_u16(0x8008AB30, 0);
        w_u16(0x8008AB32, -512);
        w_u16(0x8008AB34, 0);
        w_u16(0x8008AB36, -512);
        w_u16(0x8008AB38, 0);
        w_u16(0x8008AB3A, 0);
        w_u16(0x8008AB3C, 0);
        w_u16(0x8008AB3E, 0);
        w_u16(0x8008AB40, 0);
        w_u16(0x8008AB42, 0);
        w_u16(0x8008AB44, 0);
        w_u16(0x8008AB46, 0);
        w_u16(0x8008AB48, 0);
        w_u16(0x8008AB4A, 0);
        w_u16(0x8008AB4C, 0);
        w_u16(0x8008AB4E, 0);
        w_u16(0x8008AB50, 0);
        w_u16(0x8008AB52, 0);
        w_u16(0x8008AB54, 0);
        w_u16(0x8008AB56, 0);
        w_u16(0x8008AB58, 0);
        w_u16(0x8008AB5A, 0);
        w_u16(0x8008AB5C, 0);
        w_u16(0x8008AB5E, 0);
        w_u16(0x8008AB60, 0);
        w_u16(0x8008AB62, 0);
        w_u16(0x8008AB64, 0);
        w_u16(0x8008AB66, 0);
        w_u32(0x8008A6A8, 1200);
        w_u32(0x8008A6AC, 1090);
        w_u32(0x8008A6B0, 1780);
        w_u32(0x8008A6B8, 512);
        w_u32(0x8008A6C8, 1240);
        w_u32(0x8008A6CC, 3000);
        w_u32(0x8008A6D0, 3000);
        w_u32(0x8008A6D4, 3000);
        w_u32(0x8008A6D8, 3000);
        w_u32(0x8008A6DC, 3000);
        w_u32(0x8008A6E0, 1300);
        w_u32(0x8008A6F0, 3700);
        w_u32(0x8008A6B4, 400);
        w_u32(0x8008A6BC, 0);
        w_u32(0x8008A6C0, 400);
        w_u32(0x8008A6C4, 1024);
        w_u32(0x8008A6E4, 1000);
        w_u32(0x8008A6E8, 3222);
        w_u32(0x8008A6EC, 2048);
        w_u32(0x8008A6F4, 1400);
        w_u32(0x8008A6F8, 1200);
        w_u32(0x8008A6FC, 2048);
        w_u32(0x8008A700, 1024);
        w_u32(0x8008A704, 3222);
        w_u32(0x8008A920, 400);
        w_u32(0x8008A928, 600);
        w_u32(0x8008A930, 300);
        w_u32(0x8008A934, 500);
        w_u32(0x8008A924, 200);
        w_u32(0x8008A92C, 200);
        w_u32(0x8008A938, 164);
        w_u32(0x8008A940, 639);
        w_u32(0x8008A93C, 200);
        w_u32(0x8008A944, 0);
        w_u32(0x8008A948, 0);
        w_u32(0x8008A94C, 0);
        w_u32(0x8008A950, 0);
        w_u32(0x8008A954, 0);
        w_u32(0x8008A958, 100);
        w_u32(0x8008A95C, 100);
        w_u32(0x8008A960, 200);
        w_u32(0x8008A964, 1000);
        w_u32(0x8008A968, 200);
        w_u32(0x8008A96C, 196);
        w_u32(0x8008A970, 100);
        w_u32(0x8008A974, 100);
        w_u32(0x8008A978, 100);
        w_u32(0x8008A97C, 100);
        w_u32(0x8008A850, 0);
        w_u32(0x8008A854, 0);
        w_u32(0x8008A858, 0);
        w_u32(0x8008A85C, 0);
        w_u32(0x8008A860, 0);
        w_u32(0x8008A864, 1800);
        w_u32(0x8008A868, 0);
        w_u32(0x8008A86C, 0);
        w_u32(0x8008A870, 0);
        w_u32(0x8008A874, 0);
        w_u32(0x8008A878, 0);
        w_u32(0x8008A87C, 0);
        w_u32(0x8008A880, 0);
        w_u32(0x8008A884, 0);
        w_u32(0x8008A888, 0);
        w_u32(0x8008A88C, 0);
        w_u32(0x8008A890, 0);
        w_u32(0x8008A894, 0);
        w_u32(0x8008A898, 0);
        w_u32(0x8008A89C, 0);
        w_u32(0x8008A8A0, 100);
        w_u32(0x8008A8A4, 100);
        w_u32(0x8008A8A8, 100);
        w_u32(0x8008A8AC, 100);
        w_u8(0x8008A748, 1);
        w_u8(0x8008A749, 1);
        w_u8(0x8008A74A, 1);
        w_u8(0x8008A74B, 1);
        w_u8(0x8008A74C, 1);
        w_u8(0x8008A74D, 0);
        w_u8(0x8008A74E, 1);
        w_u8(0x8008A74F, 2);
        w_u8(0x8008A750, 1);
        w_u8(0x8008A751, 1);
        w_u8(0x8008A752, 1);
        w_u8(0x8008A753, 1);
        w_u8(0x8008A754, 1);
        w_u8(0x8008A755, 1);
        w_u8(0x8008A756, 1);
        w_u8(0x8008A757, 1);
        w_u8(0x8008A758, 3);
        w_u8(0x8008A759, 1);
        w_u8(0x8008A75A, 0);
        w_u8(0x8008A75B, 1);
        w_u8(0x8008A75C, 1);
        w_u8(0x8008A75D, 0);
        w_u8(0x8008A75E, 1);
        w_u8(0x8008A75F, 2);
        w_u16(0x8008A8F0, 8);
        w_u16(0x8008A8F2, 8);
        w_u16(0x8008A8F4, 8);
        w_u16(0x8008A8F6, 8);
        w_u16(0x8008A8F8, 8);
        w_u16(0x8008A8FA, 0);
        w_u16(0x8008A8FC, 4);
        w_u16(0x8008A8FE, 8);
        w_u16(0x8008A900, 8);
        w_u16(0x8008A902, 8);
        w_u16(0x8008A904, 8);
        w_u16(0x8008A906, 8);
        w_u16(0x8008A908, 8);
        w_u16(0x8008A90A, 8);
        w_u16(0x8008A90C, 8);
        w_u16(0x8008A90E, 8);
        w_u16(0x8008A910, 0);
        w_u16(0x8008A912, 8);
        w_u16(0x8008A914, 0);
        w_u16(0x8008A916, 8);
        w_u16(0x8008A918, 8);
        w_u16(0x8008A91A, 0);
        w_u16(0x8008A91C, 8);
        w_u16(0x8008A91E, 8);
        w_u16(0x8008A790, 2);
        w_u16(0x8008A792, 2);
        w_u16(0x8008A794, 2);
        w_u16(0x8008A796, 2);
        w_u16(0x8008A798, 2);
        w_u16(0x8008A79A, 0);
        w_u16(0x8008A79C, 2);
        w_u16(0x8008A79E, 2);
        w_u16(0x8008A7A0, 2);
        w_u16(0x8008A7A2, 2);
        w_u16(0x8008A7A4, 2);
        w_u16(0x8008A7A6, 2);
        w_u16(0x8008A7A8, 2);
        w_u16(0x8008A7AA, 2);
        w_u16(0x8008A7AC, 2);
        w_u16(0x8008A7AE, 2);
        w_u16(0x8008A7B0, 0);
        w_u16(0x8008A7B2, 2);
        w_u16(0x8008A7B4, 0);
        w_u16(0x8008A7B6, 2);
        w_u16(0x8008A7B8, 2);
        w_u16(0x8008A7BA, 0);
        w_u16(0x8008A7BC, 2);
        w_u16(0x8008A7BE, 2);
        w_u16(0x8008A820, 10);
        w_u16(0x8008A82C, 8);
        w_u16(0x8008A822, 10);
        w_u16(0x8008A824, 10);
        w_u16(0x8008A826, 10);
        w_u16(0x8008A828, 10);
        w_u16(0x8008A832, 10);
        w_u16(0x8008A834, 10);
        w_u16(0x8008A836, 10);
        w_u16(0x8008A838, 10);
        w_u16(0x8008A83A, 10);
        w_u16(0x8008A83C, 10);
        w_u16(0x8008A83E, 10);
        w_u16(0x8008A842, 10);
        w_u16(0x8008A846, 10);
        w_u16(0x8008A848, 10);
        w_u16(0x8008A82A, 0);
        w_u16(0x8008A82E, 128);
        w_u16(0x8008A830, 18);
        w_u16(0x8008A840, 128);
        w_u16(0x8008A844, 0);
        w_u16(0x8008A84A, 0);
        w_u16(0x8008A84C, 12);
        w_u16(0x8008A84E, 128);
        w_u8(0x8008AB68, -1);
        w_u8(0x8008AB69, -64);
        w_u8(0x8008AB6A, 0);
        w_u8(0x8008AB6B, 0);
        w_u8(0x8008AB6C, -1);
        w_u8(0x8008AB6D, 0);
        w_u8(0x8008AB6E, 80);
        w_u8(0x8008AB6F, 0);
        w_u8(0x8008AB70, 64);
        w_u8(0x8008AB71, 0);
        w_u8(0x8008AB72, 0);
        w_u8(0x8008AB73, 0);
        w_u8(0x8008AB74, 0);
        w_u8(0x8008AB75, 0);
        w_u8(0x8008AB76, 0);
        w_u8(0x8008AB77, 0);
        w_u8(0x8008AB78, 0);
        w_u8(0x8008AB79, 0);
        w_u8(0x8008AB7A, 0);
        w_u8(0x8008AB7B, 120);
        w_u8(0x8008AB7C, 0);
        w_u8(0x8008AB7D, 0);
        w_u8(0x8008AB7E, 120);
        w_u8(0x8008AB7F, 0);
        w_u8(0x8008A7C0, -1);
        w_u8(0x8008A7C1, 0);
        w_u8(0x8008A7C2, 0);
        w_u8(0x8008A7C3, 0);
        w_u8(0x8008A7C4, 0x80);
        w_u8(0x8008A7C5, 0);
        w_u8(0x8008A7C6, 0);
        w_u8(0x8008A7C7, 120);
        w_u8(0x8008A7C8, 64);
        w_u8(0x8008A7C9, 120);
        w_u8(0x8008A7CA, 120);
        w_u8(0x8008A7CB, 120);
        w_u8(0x8008A7CC, 120);
        w_u8(0x8008A7CD, 120);
        w_u8(0x8008A7CE, 120);
        w_u8(0x8008A7CF, 120);
        w_u8(0x8008A7D0, 0);
        w_u8(0x8008A7D1, 120);
        w_u8(0x8008A7D2, 0);
        w_u8(0x8008A7D3, 0);
        w_u8(0x8008A7D4, 0);
        w_u8(0x8008A7D5, 0);
        w_u8(0x8008A7D6, 0);
        w_u8(0x8008A7D7, 0);
        w_u8(0x8008ACB0, 32);
        w_u8(0x8008ACB1, -64);
        w_u8(0x8008ACB2, -16);
        w_u8(0x8008ACB3, -48);
        w_u8(0x8008ACB4, 32);
        w_u8(0x8008ACB5, 0);
        w_u8(0x8008ACB6, 0);
        w_u8(0x8008ACB7, 0);
        w_u8(0x8008ACB8, 64);
        w_u8(0x8008ACB9, 0);
        w_u8(0x8008ACBA, 0);
        w_u8(0x8008ACBB, 0);
        w_u8(0x8008ACBC, 0);
        w_u8(0x8008ACBD, 0);
        w_u8(0x8008ACBE, 0);
        w_u8(0x8008ACBF, 0);
        w_u8(0x8008ACC0, 0);
        w_u8(0x8008ACC1, 0);
        w_u8(0x8008ACC2, 0);
        w_u8(0x8008ACC3, 0);
        w_u8(0x8008ACC4, -56);
        w_u8(0x8008ACC5, 0);
        w_u8(0x8008ACC6, 0);
        w_u8(0x8008ACC7, 0);
        w_u16(0x8008A7D8, 256);
        w_u16(0x8008A7DC, 384);
        w_u16(0x8008A7DA, 256);
        w_u16(0x8008A7DE, 256);
        w_u16(0x8008A7E0, 256);
        w_u16(0x8008A7E2, 256);
        w_u16(0x8008A7E4, 256);
        w_u16(0x8008A7E6, 512);
        w_u16(0x8008A7E8, 256);
        w_u16(0x8008A7EA, 256);
        w_u16(0x8008A7EC, 256);
        w_u16(0x8008A7EE, 256);
        w_u16(0x8008A7F0, 256);
        w_u16(0x8008A7F2, 256);
        w_u16(0x8008A7F4, 256);
        w_u16(0x8008A7F6, 256);
        w_u16(0x8008A7F8, 256);
        w_u16(0x8008A7FA, 256);
        w_u16(0x8008A7FC, 256);
        w_u16(0x8008A7FE, 256);
        w_u16(0x8008A800, 512);
        w_u16(0x8008A802, 512);
        w_u16(0x8008A804, 512);
        w_u16(0x8008A806, 512);
        w_u16(0x8008A9F8, 0);
        w_u16(0x8008A9FA, 0);
        w_u16(0x8008A9FC, 0);
        w_u16(0x8008A9FE, 0);
        w_u16(0x8008AA00, 0);
        w_u16(0x8008AA02, 0);
        w_u16(0x8008AA04, 0);
        w_u16(0x8008AA06, 180);
        w_u16(0x8008AA08, 0);
        w_u16(0x8008AA0A, 0);
        w_u16(0x8008AA0C, 0);
        w_u16(0x8008AA0E, 0);
        w_u16(0x8008AA10, 0);
        w_u16(0x8008AA12, 0);
        w_u16(0x8008AA14, 0);
        w_u16(0x8008AA16, 0);
        w_u16(0x8008AA18, 128);
        w_u16(0x8008AA1A, 0);
        w_u16(0x8008AA1C, 0);
        w_u16(0x8008AA1E, 0);
        w_u16(0x8008AA20, 0);
        w_u16(0x8008AA22, 0);
        w_u16(0x8008AA24, 0);
        w_u16(0x8008AA26, 0);
        w_u8(0x8008A808, 0);
        w_u8(0x8008A809, 0);
        w_u8(0x8008A80A, 0);
        w_u8(0x8008A80B, 0);
        w_u8(0x8008A80C, 0);
        w_u8(0x8008A80D, 0);
        w_u8(0x8008A80E, 0);
        w_u8(0x8008A80F, 8);
        w_u8(0x8008A810, 0);
        w_u8(0x8008A811, 0);
        w_u8(0x8008A812, 0);
        w_u8(0x8008A813, 0);
        w_u8(0x8008A814, 0);
        w_u8(0x8008A815, 0);
        w_u8(0x8008A816, 0);
        w_u8(0x8008A817, 0);
        w_u8(0x8008A818, 0x80);
        w_u8(0x8008A819, 0);
        w_u8(0x8008A81A, 0);
        w_u8(0x8008A81B, 0);
        w_u8(0x8008A81C, 0);
        w_u8(0x8008A81D, 0);
        w_u8(0x8008A81E, 0);
        w_u8(0x8008A81F, 0);
        w_u8(0x8008A9E0, 0);
        w_u8(0x8008A9E1, 0);
        w_u8(0x8008A9E2, 0);
        w_u8(0x8008A9E3, 0);
        w_u8(0x8008A9E4, 0);
        w_u8(0x8008A9E5, 0);
        w_u8(0x8008A9E6, 0);
        w_u8(0x8008A9E7, 100);
        w_u8(0x8008A9E8, 0);
        w_u8(0x8008A9E9, 0);
        w_u8(0x8008A9EA, 0);
        w_u8(0x8008A9EB, 0);
        w_u8(0x8008A9EC, 0);
        w_u8(0x8008A9ED, 0);
        w_u8(0x8008A9EE, 0);
        w_u8(0x8008A9EF, 0);
        w_u8(0x8008A9F0, 0x80);
        w_u8(0x8008A9F1, 0);
        w_u8(0x8008A9F2, 0);
        w_u8(0x8008A9F3, 0);
        w_u8(0x8008A9F4, 0);
        w_u8(0x8008A9F5, 0);
        w_u8(0x8008A9F6, 0);
        w_u8(0x8008A9F7, 0);
        w_u32(0x8008ABB0, 4096);
        w_u32(0x8008ABB4, 4096);
        w_u32(0x8008ABB8, 4096);
        w_u32(0x8008ABBC, 4096);
        w_u32(0x8008ABC0, 4096);
        w_u32(0x8008ABC4, 4096);
        w_u32(0x8008ABC8, 4096);
        w_u32(0x8008ABCC, 820);
        w_u32(0x8008ABD0, 4096);
        w_u32(0x8008ABD4, 4096);
        w_u32(0x8008ABD8, 4096);
        w_u32(0x8008ABDC, 4096);
        w_u32(0x8008ABE0, 4096);
        w_u32(0x8008ABE4, 4096);
        w_u32(0x8008ABE8, 4096);
        w_u32(0x8008AA98, 184320);
        w_u32(0x8008AA9C, 245760);
        w_u32(0x8008AAA0, 204800);
        w_u32(0x8008AAA4, 184320);
        w_u32(0x8008AAA8, 122880);
        w_u32(0x8008AAAC, 245760);
        w_u32(0x8008AAB0, 143360);
        w_u32(0x8008AAB4, 122880);
        w_u32(0x8008AAB8, 184320);
        w_u32(0x8008AABC, 184320);
        w_u32(0x8008AAC0, 184320);
        w_u32(0x8008AAC4, 245760);
        w_u32(0x8008AAC8, 245760);
        w_u32(0x8008AACC, 245760);
        w_u32(0x8008AAD0, 245760);
        w_u32(0x8008AAD4, 245760);
        w_u32(0x8008A708, 4096);
        w_u32(0x8008A70C, 4096);
        w_u32(0x8008A710, 4096);
        w_u32(0x8008A714, 4096);
        w_u32(0x8008A718, 4096);
        w_u32(0x8008A71C, 4096);
        w_u32(0x8008A720, 4096);
        w_u32(0x8008A724, 4096);
        w_u32(0x8008A728, 0x4000);
        w_u32(0x8008A72C, 4096);
        w_u32(0x8008A730, 4096);
        w_u32(0x8008A734, 4096);
        w_u32(0x8008A738, 4096);
        w_u32(0x8008A73C, 4096);
        w_u32(0x8008A740, 4096);
        w_u32(0x8008A744, 4096);
        w_u32(0x8008A8B0, 2);
        w_u32(0x8008A8B4, 2);
        w_u32(0x8008A8B8, 2);
        w_u32(0x8008A8BC, 2);
        w_u32(0x8008A8C0, 2);
        w_u32(0x8008A8C4, 2);
        w_u32(0x8008A8C8, 2);
        w_u32(0x8008A8CC, 2);
        w_u32(0x8008A8D0, 2);
        w_u32(0x8008A8D4, 2);
        w_u32(0x8008A8D8, 2);
        w_u32(0x8008A8DC, 2);
        w_u32(0x8008A8E0, 2);
        w_u32(0x8008A8E4, 2);
        w_u32(0x8008A8E8, 2);
        w_u32(0x8008A8EC, 2);
        w_u32(0x8008AA28, 3);
        w_u32(0x8008AA2C, 5);
        w_u32(0x8008AA30, 5);
        w_u32(0x8008AA34, 4);
        w_u32(0x8008AA38, 5);
        w_u32(0x8008AA3C, 3);
        w_u32(0x8008AA40, 4);
        w_u32(0x8008AA44, 5);
        w_u32(0x8008AA48, 5);
        w_u32(0x8008AA4C, 5);
        w_u32(0x8008AA50, 5);
        w_u32(0x8008AA54, 5);
        w_u32(0x8008AA58, 4);
        w_u32(0x8008AA5C, 5);
        w_u32(0x8008AA60, 5);
        w_u32(0x8008AA64, 5);
        w_u16(0x80089D74, 500);
        w_u16(0x80089D1C, 2048);
        w_u32(0x80089D48, 1024);
        w_u32(0x80089D58, 764);
        w_u32(0x80089D5C, 640);
        w_u32(0x80089D28, 760);
        w_u32(0x80089D34, 2000);
        w_u32(0x80089D04, 3072);
        w_u32(0x80089D6C, 800);
        w_u32(0x80089D0C, 800);
        w_u32(0x80089D54, 1940);
        w_u32(0x80089D3C, 1940);
        w_u32(0x80089D70, 30000);
        w_u32(0x80089D4C, 700);
        w_u32(0x80089D2C, 700);
        w_u32(0x80089D50, 2048);
        w_u32(0x80089D68, 2048);
        w_u32(0x80089D38, 2048);
        w_u32(0x80089D30, 2048);
        w_u32(0x80089D64, 6144);
        w_u32(0x80089D60, 10);
        w_u32(0x80089D40, -6291456);
        w_u32(0x80089D8C, 2048);
        w_u32(0x80089D44, 12288);
        w_u32(0x80089D78, -6291456);
        w_u32(0x80089D10, 0x2000);
        w_u32(0x80089D00, 20);
        w_u32(0x80089D80, -2097152);
        w_u32(0x80089D88, 10);
        w_u32(0x80089D7C, 12288);
        w_u32(0x80089D24, 6144);
        w_u32(0x80089D84, 12288);
        w_u32(0x80089D18, 12288);
        w_u32(0x80089D08, 222);
    }
    return sub_8002D110();
}

/* Unverified draft; TODO items require later review */
void sub_8003A070(void)
{
    FUNCTION_MARKER(0x8003A070, "SCUS_942.49");
    uint32 loading_environment;
    uint32 peer_pause;
    uint32 local_clock, peer_clock;
    uint32 local_checksum, peer_checksum;

    uint32 crt_guard = r_u32(0x80087ce8);
    if (crt_guard == 0)
    {
        w_u32(0x80087ce8, 1);
        /* original constructor count is zero */
    }
    ResetCallback();
    InitGeom();
    xport_gte_bind_normalization_profile((const sint16 *)psx_addr(0x8008171C, 1024), -320, 512, 1);
    FlushCache();
    ResetGraph(0);
    SetGraphDebug(0);
    SetDispMask(1);
    sub_80060794(0);
    sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
    uint32 startup_index = 0;
    pad_initialize();
    settings_initialize();
    sub_80040028();
    sub_800408A4(16);
#if defined(AP_WEB)
#if 0
    sub_800562C0(0, 0);
#endif
#else
    sub_800562C0(0, 0);
#endif
    sub_800562C0(1, 1);
    uint32 audio_mode = match_settings.options.music_volume;
    loading_environment = ASSET_LEGAL;
    sub_800408A4(audio_mode);
    music_read_toc();
    sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
    sound_set_effects_volume(match_settings.options.sound_volume);
    GAME_CAMERA *startup_record = frame_render.cameras;
    do
    {
        startup_record->reset = 0;
        startup_record->mode = 3;
        startup_index += 1;
        ++startup_record;
    } while ((sint32)startup_index < 5);

    for (;;)
    {
        frame_clock_disconnect();
        pad_stop_feedback();
        DrawSync(0);
        objects_clear();
        if (match_settings.tournament.ending_movie != 0xffffffff)
        {
            sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
            sub_800408A4(16);
            sub_800562C0(match_settings.tournament.ending_movie, 0);
            sub_800408A4(match_settings.options.music_volume);
            sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
            match_settings.tournament.ending_movie = 0xffffffff;
            match_settings.flow.current_mode = 0;
            uint32 bytes = asset_files[ASSET_TITLE].bytes;
            uint32 capacity = (bytes + 2048) & ~2047u;
            TIM_VIEW screen = {malloc(capacity), bytes};
            if (!screen.data)
                draft_unimplemented("Cannot allocate loading screen");
            assets_load_file(ASSET_TITLE, screen.data, capacity, NULL);
            DISPENV display_environment;
            SetDefDispEnv(&display_environment, 0, 0, 320, 240);
            uint32 screen_x = (uint16)match_settings.options.screen_x;
            uint32 screen_y = (uint16)match_settings.options.screen_y;
            display_environment.screen.w = 256;
            display_environment.screen.h = 256;
            display_environment.screen.x = screen_x;
            display_environment.screen.y = screen_y;
            PutDispEnv(&display_environment);
            DrawSync(0);
            tim_upload(screen);
            free(screen.data);
        }
        match_apply_settings();
        if (match_settings.flow.reset_display != 0)
        {
            sub_80039F84(0, 240, 1024, 272, 0, 0, 0);
            sub_80039F84(640, 0, 384, 512, 0, 0, 0);
            uint32 bytes = asset_files[loading_environment].bytes;
            uint32 capacity = (bytes + 2048) & ~2047u;
            TIM_VIEW screen = {malloc(capacity), bytes};
            if (!screen.data)
                draft_unimplemented("Cannot allocate loading screen");
            assets_load_file(loading_environment, screen.data, capacity, NULL);
            sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
            tim_upload(screen);
            free(screen.data);
            loading_environment = ASSET_TITLE;
            assets_load_stage();
        }
        heap_reset(1);
        sub_800408A4(match_settings.options.music_volume);
        if (match_settings.game_type == 0)
        {
            uint32 previous = music_track_count();
            uint32 parameter = match_settings.stage;
            music_play(2, MUSIC_WITH_INTRO, (const uint32[]){previous + parameter - 8, parameter});
        }
        else
        {
            uint32 parameter;
            if (match_settings.flow.display_mode == 2)
                parameter = 8;
            else
                parameter = match_settings.stage;
            music_play(1, MUSIC_STAGE, (const uint32[]){parameter});
        }
        sound_stop_all();
        uint32 state_player = 0;
        if ((sint32)match_settings.local_players > 0)
        {
            GAME_CAMERA *destination = frame_render.cameras;
            do
            {
                destination->orbit = 0;
                uint32 value = match_settings.players[state_player].controls.camera;
                ++state_player;
                destination->mode = value;
                uint32 count = match_settings.local_players;
                ++destination;
                if ((sint32)state_player >= (sint32)count)
                    break;
            } while (1);
        }
        frame_buffers_init();
        hud_reset_messages();
        sub_8002C334();
        world_init_navigation();
        world_spawn_objects();
        sub_800452C4();
        if (match_settings.remote_players != 0)
        {
            serial_set_timeout(0, (SERIAL_TIMEOUT_CONFIG){NULL, 5, NULL, 0});
            if (serial_handshake(match_settings.human_players, 0) == 0)
            {
                for (uint32 screen = 0; screen < 2; ++screen)
                {
                    DRAWENV draw_environment;
                    SetDefDrawEnv(&draw_environment, screen * 320, 0, 320, 240);
                    PutDrawEnv(&draw_environment);
                    frame_advance();
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        AddPrim(frame_render.draw->ordering, &frame_render.draw->layers[index]);
                    }
                    uint32 red = terrain.environment.text.red;
                    uint32 glyph_height = small_font.line_height;
                    uint32 green = terrain.environment.text.green;
                    uint32 y = 120 - (glyph_height >> 1) - glyph_height;
                    uint32 blue = terrain.environment.text.blue;
                    hud_draw_text("WAITING FOR", &small_font, 160, y, frame_render.draw->ordering, 22, red, green, blue, 2u, 2u);
                    red = terrain.environment.text.red;
                    glyph_height = small_font.line_height;
                    green = terrain.environment.text.green;
                    y = (glyph_height >> 1) + 120;
                    blue = terrain.environment.text.blue;
                    hud_draw_text("OTHER CONSOLE", &small_font, 160, y, frame_render.draw->ordering, 22, red, green, blue, 2u, 2u);
                    menu_draw_help(&menu_help[HELP_QUIT]);
                    DrawOTag(&frame_render.draw->ordering[2047]);
                    DrawSync(0);
                }
                for (;;)
                {
                    /* keep cancellation responsive while waiting for a peer */
                    VSync(0);
                    if (serial_handshake(match_settings.human_players, 0) != 0)
                        break;
                    if (match_settings.flow.requested_mode != 0)
                        break;
                    pad_poll(8);
                    if ((pad_inputs[0].pressed & 16) != 0)
                    {
                        uint32 cancellation = match_settings.options.in_game_menu != 0 ? 1 : 4;
                        match_settings.flow.requested_mode = cancellation;
                    }
                }
            }
            serial_set_timeout(1, (SERIAL_TIMEOUT_CONFIG){&frame_clock.ticks, 5, NULL, 0});
        }
        pad_poll(8);
        pad_poll(8);
        pad_poll(8);
        uint32 player_count = match_settings.local_players;
        sint8 last_identifier = (sint8)pad_inputs[player_count - 1].port;
        if (last_identifier != -1 && (sint32)player_count > 0)
        {
            uint32 player = 0;
            const PAD_INPUT *packet = pad_inputs;
            do
            {
                uint32 identifier = packet->port;
                saved_pad_ids[player] = (uint8)identifier;
                uint32 count = match_settings.local_players;
                ++player;
                ++packet;
                if ((sint32)player >= (sint32)count)
                    break;
            } while (1);
        }
        if (match_settings.flow.display_mode != 0 || match_settings.remote_players != 0)
        {
            pad_reset_inputs();
        }
        if ((sint32)match_settings.local_players > 0)
        {
            uint32 player = 0;
            do
            {
                uint32 enabled = 0;
                if (match_settings.flow.current_mode == 3)
                    enabled = match_settings.players[player].controls.vibration != 0;
                pad_enable_feedback(player, enabled);
                uint32 count = match_settings.local_players;
                ++player;
                if ((sint32)player >= (sint32)count)
                    break;
            } while (1);
        }
        peer_pause = 0;
        frame_clock_reset();
        uint32 main_cancellation = match_settings.flow.requested_mode;
        match_iteration = 0;
        uint32 main_render_this_iteration = 1;
        if (main_cancellation == 0)
        {
            for (;;)
            {
                if (main_render_this_iteration != 0)
                {
                    frame_advance();
                }
                pad_poll(4);
                if (match_settings.flow.display_mode == 0)
                {
                    uint32 mode = match_settings.flow.current_mode;
                    if (mode - 1 < 2)
                    {
                        uint32 pressed = pad_inputs[0].pressed & 0x800;
                        if (pressed != 0 || (mode == 1 && pad_inputs[0].idle_frames >= 1800))
                        {
                            if (match_settings.options.in_game_menu != 0)
                            {
                                if (pressed != 0)
                                    match_settings.flow.display_mode = 1;
                                else
                                    match_settings.flow.requested_mode = 1;
                            }
                            else
                            {
                                match_settings.flow.requested_mode = 4;
                            }
                            uint32 buttons = pad_inputs[0].pressed;
                            pad_inputs[0].idle_frames = 0;
                            pad_inputs[0].pressed = (uint16)(buttons & 0xf7ff);
                        }
                    }
                    else
                    {
                        uint32 count = match_settings.local_players;
                        if ((sint32)count > 0)
                        {
                            uint32 player = 0;
                            const PAD_INPUT *packet = pad_inputs;
                            do
                            {
                                uint32 changed = packet->pressed & 0x800;
                                if (changed == 0)
                                {
                                    sint8 saved = (sint8)saved_pad_ids[player];
                                    sint8 current = (sint8)packet->port;
                                    if (saved != current)
                                        changed = 1;
                                    else if (packet->disconnected_frames >= 10)
                                        changed = 1;
                                }
                                if (changed != 0 && match_settings.flow.current_mode == 3)
                                {
                                    match_settings.pause_player = player + 1;
                                    break;
                                }
                                ++player;
                                ++packet;
                                if ((sint32)player >= (sint32)count)
                                    break;
                            } while (1);
                        }
                    }
                }
                if (match_settings.remote_players != 0 && match_settings.flow.current_mode == 3)
                {
                    uint32 first_check = match_get_iteration();
                    local_clock = first_check;
                    uint32 second_check = match_random_state();
                    local_checksum = second_check;
                    for (;;)
                    {
                        /* original receive-ownership repair: TM3-MAIN-SERIAL-001 */
                        uint32 serial_role = serial_get_role();
                        uint32 success = serial_transfer(&match_settings.pause_player, 4, &peer_pause, 4);
                        if (success != 0 && (serial_role == 1 || serial_role == 2) && match_settings.pause_player == 0 && peer_pause == 0)
                        {
                            uint32 local_count = match_settings.local_players;
                            uint32 other_count = match_settings.remote_players;
                            if (local_count > 4 || other_count > 4)
                                draft_unimplemented("Invalid Link input count");
                            success = serial_transfer(pad_inputs, local_count * 24, pad_inputs + local_count, other_count * 24);
                            if (success != 0)
                            {
                                success = serial_transfer(&local_clock, 4, &peer_clock, 4);
                                if (success != 0)
                                    success = serial_transfer(&local_checksum, 4, &peer_checksum, 4);
                            }
                        }
                        else
                        {
                            success = 0;
                        }
                        if (success == 0)
                        {
                            if (match_settings.flow.requested_mode != 0)
                                break;
                            uint32 other_changed = peer_pause;
                            uint32 result = pause_run(other_changed);
                            if (result == 5)
                            {
                                uint32 cancellation = match_settings.options.in_game_menu != 0 ? 1 : 4;
                                match_settings.flow.requested_mode = cancellation;
                            }
                            continue;
                        }
                        if (match_settings.flow.requested_mode != 0)
                            break;
                        uint32 received = peer_clock;
                        uint32 sent = local_clock;
                        if (received != sent)
                        {
                            match_handle_link_error(1);
                        }
                        else
                        {
                            received = peer_checksum;
                            sent = local_checksum;
                            if (received != sent)
                                match_handle_link_error(2);
                        }
                        break;
                    }
                }
                else if (match_settings.pause_player != 0)
                {
                    uint32 result = pause_run(0);
                    if (result == 5)
                    {
                        uint32 cancellation = match_settings.options.in_game_menu != 0 ? 1 : 4;
                        match_settings.flow.requested_mode = cancellation;
                    }
                }
                objects_update();
                if ((sint32)match_settings.local_players > 0)
                {
                    uint32 player = 0;
                    const PAD_INPUT *packet = pad_inputs;
                    GAME_CAMERA *record = frame_render.cameras;
                    do
                    {
                        camera_update(record, packet);
                        ++packet;
                        uint32 count = match_settings.local_players;
                        ++player;
                        ++record;
                        if ((sint32)player >= (sint32)count)
                            break;
                    } while (1);
                }
                sound_mix_voices();
                world_animate_texture();
                hud_tick_messages();
                if (main_render_this_iteration == 0)
                {
                    VSync(0);
                }
                else
                {
                    frame_render_views();
                    frame_wait();
                }
                uint32 main_special_mode = match_settings.flow.display_mode;
                if (main_special_mode != 0)
                {
                    sub_8004C73C();
                }
                else if ((sint32)match_settings.local_players > 0)
                {
                    uint32 player = 0;
                    const PAD_INPUT *packet = pad_inputs;
                    GAME_CAMERA *record = frame_render.cameras;
                    do
                    {
                        if ((packet->pressed & 0x100) != 0)
                        {
                            uint32 selection = record->mode + 1;
                            record->mode = selection;
                            if (selection >= 4)
                                record->mode = 0;
                            record->reset = 1;
                        }
                        else
                        {
                            record->reset = 0;
                        }
                        uint32 selection = record->mode;
                        ++record;
                        ++packet;
                        ++player;
                        match_settings.players[player - 1].controls.camera = selection;
                        uint32 count = match_settings.local_players;
                        if ((sint32)player >= (sint32)count)
                            break;
                    } while (1);
                }
                if (main_special_mode == 0 && match_settings.flow.current_mode - 1 < 2)
                {
                    uint32 toggle_render = 0;
                    uint32 player = 0;
                    if ((sint32)match_settings.local_players > 0)
                    {
                        const PAD_INPUT *packet = pad_inputs;
                        GAME_CAMERA *record = frame_render.cameras;
                        do
                        {
                            GAME_OBJECT *selected = record->vehicle;
                            if (selected == 0)
                            {
                                if ((packet->pressed & 12) != 0)
                                {
                                    GAME_OBJECT *first = match_settings.registry.vehicles[0];
                                    record->reset = 1;
                                    record->vehicle = first;
                                }
                            }
                            else
                            {
                                uint32 length = match_settings.registry.count;
                                uint32 index = 0;
                                if ((sint32)length > 0)
                                {
                                    do
                                    {
                                        if (selected == match_settings.registry.vehicles[index])
                                            break;
                                        ++index;
                                    } while ((sint32)index < (sint32)length);
                                }
                                if ((packet->pressed & 4) != 0)
                                {
                                    --index;
                                    if ((sint32)index < 0)
                                        index = match_settings.registry.count - 1;
                                }
                                if ((packet->pressed & 8) != 0)
                                {
                                    length = match_settings.registry.count;
                                    ++index;
                                    if ((sint32)index >= (sint32)length)
                                        index = 0;
                                }
                                XASSERT(index < VEHICLE_CAPACITY);
                                GAME_OBJECT *previous = record->vehicle;
                                GAME_OBJECT *next = match_settings.registry.vehicles[index];
                                if (previous != next)
                                {
                                    record->vehicle = next;
                                    record->reset = 1;
                                }
                            }
                            if ((packet->buttons & 2) != 0)
                                record->orbit = record->orbit - 16;
                            if ((packet->buttons & 1) != 0)
                                record->orbit = record->orbit + 16;
                            if ((packet->buttons & 0x8000) != 0)
                            {
                                VSync(0);
                                VSync(0);
                                VSync(0);
                            }
                            uint32 buttons = packet->buttons;
                            if ((buttons & 0x2000) != 0)
                                toggle_render = 1;
                            if ((buttons & 0x4000) != 0)
                            {
                                sound_stop_all();
                                do
                                {
                                    VSync(0);
                                    pad_poll(8);
                                    VSync(0);
                                } while ((packet->buttons & 0x4000) != 0);
                            }
                            ++packet;
                            uint32 count = match_settings.local_players;
                            ++player;
                            ++record;
                            if ((sint32)player >= (sint32)count)
                                break;
                        } while (1);
                    }
                    if (toggle_render != 0 && main_render_this_iteration != 0)
                        main_render_this_iteration = 0;
                    else
                        main_render_this_iteration = 1;
                }
                match_update_outcome();
                uint32 iteration = match_iteration;
                uint32 cancellation = match_settings.flow.requested_mode;
                match_iteration = iteration + 1;
                /* repeat the inner loop only when cancellation is zero */
                if (cancellation != 0)
                    break;
            }
        }
        sound_stop_all();
        nullsub_6();
    }
}

/* Unverified draft; TODO items require later review */
uint32 menu_draw(void)
{
    FUNCTION_MARKER(0x8004D838, "SCUS_942.49");
    uint32 text_x_storage;
    FRAME_PACKETS *draw = frame_render.draw;
    MENU_PACKETS *packets = &draw->menu;
    for (uint32 layer = 0; layer < 3; ++layer)
    {
        AddPrim(draw->ordering, &draw->layers[layer]);
    }
    MENU_PAGE *menu = menu_state.page;
    sint32 title_y = menu->title_y;
    if (menu == &menu_pages[PAGE_ROOT])
    {
        static const uint8 palette[8][3] = {
            {255, 128, 128}, {255, 192, 128}, {255, 255, 128}, {128, 128, 128},
            {128, 171, 255}, {149, 128, 255}, {123, 73, 149}, {64, 64, 64}
        };
        for (uint32 corner = 0; corner < 4; ++corner)
        {
            uint8 *current = menu_state.logo[corner].current;
            uint8 *target = menu_state.logo[corner].target;
            uint32 *velocity = menu_state.logo[corner].velocity;
            if (current[0] == target[0] && current[1] == target[1] && current[2] == target[2])
            {
                const uint8 *color = palette[match_random() % 8];
                memcpy(target, color, 3);
                for (uint32 channel = 0; channel < 3; ++channel)
                {
                    sint32 difference = target[channel] - current[channel];
                    sint32 factor = match_settings.flow.display_mode == 2 ? 204 : 136;
                    sint32 step = (difference * factor + 2048) >> 12;
                    if (!step)
                        step = (difference > 0) - (difference < 0);
                    velocity[channel] = (uint32)step;
                }
            }
            for (uint32 channel = 0; channel < 3; ++channel)
            {
                sint32 difference = current[channel] - target[channel];
                uint32 distance = difference < 0 ? (uint32)-difference : (uint32)difference;
                uint32 sign = 0u - (velocity[channel] >> 31);
                uint32 magnitude = (velocity[channel] ^ sign) - sign;
                if ((sint32)distance < (sint32)magnitude)
                    current[channel] = target[channel];
                else
                    current[channel] = (uint8)(current[channel] + (uint8)velocity[channel]);
            }
        }
        POLY_GT4 *poly = &packets->logo;
        const uint8 *color = menu_state.logo[0].current;
        setRGB0(poly, color[0], color[1], color[2]);
        color = menu_state.logo[1].current;
        setRGB1(poly, color[0], color[1], color[2]);
        color = menu_state.logo[2].current;
        setRGB2(poly, color[0], color[1], color[2]);
        color = menu_state.logo[3].current;
        setRGB3(poly, color[0], color[1], color[2]);
        AddPrim(&draw->layers[1], poly);
        AddPrim(&draw->layers[1], &packets->logo_shadow);
    }
    else if (menu->title)
    {
        uint32 center = 160;
        if (match_settings.flow.display_mode == 2 && menu_vehicle_category(menu))
            center = 240;
        MENU_PAGE *current_menu = menu_state.page;
        const char *title = current_menu->title;
        uint32 title_width = sub_80049238(&text_x_storage, &title_font, title, 2 * center);
        uint32 title_x = text_x_storage;
        current_menu = menu_state.page;
        uint32 red = terrain.environment.title.red;
        uint32 green = terrain.environment.title.green;
        uint32 blue = terrain.environment.title.blue;
        title = current_menu->title;
        uint32 edge_y = (uint32)title_y - 1;
        hud_draw_text(title, &title_font, title_x, (uint32)title_y, &draw->layers[1], 18, red, green, blue, 1u, 1u);

        title_x = (uint16)text_x_storage;
        uint32 left = title_x - 12;
        uint32 right = title_x + title_width + 12;
        uint32 top = edge_y - 2;
        uint32 half_height = (title_font.line_height + 4) >> 1;
        uint32 bottom = top + 2 * half_height;
        for (uint32 index = 0; index < 2; ++index)
        {
            POLY_G4 *poly = &packets->title[index];
            for (uint32 corner = 0; corner < 4; ++corner)
            {
                poly->p[corner].xy.x = (sint16)((corner & 1) ? right : left);
                poly->p[corner].xy.y = (sint16)(top + (index + (corner >> 1)) * half_height);
            }
            AddPrim(&draw->layers[1], poly);
        }
        AddPrim(&draw->layers[1], &packets->title_mode);
        TILE *edges = packets->title_edges;
        setXY0(&edges[0], left - 1, top - 1);
        setWH(&edges[0], right - left + 1, 1);
        setXY0(&edges[1], right, top - 1);
        setWH(&edges[1], 1, bottom - top + 1);
        setXY0(&edges[2], left, bottom);
        setWH(&edges[2], right - left + 1, 1);
        setXY0(&edges[3], left - 1, top);
        setWH(&edges[3], 1, bottom - top + 1);
        for (uint32 edge = 0; edge < 4; ++edge)
        {
            AddPrim(&draw->layers[1], &edges[edge]);
        }
    }
    menu = menu_state.page;
    sint32 selected = menu->selected;
    uint32 help_index = selected == -1 ? 0 : (uint32)selected;
    const MENU_HELP *help = menu->items[help_index].help;
    if (help)
        menu_draw_help(help);
    menu = menu_state.page;
    uint32 count = menu->count;
    uint32 y = (uint32)menu->y;
    if (count)
    {
        uint32 index = 0;
        do
        {
            sint32 x = menu->x;
            if (x == -1)
            {
                const char *title = menu->items[index].title;
                sub_80049238(&text_x_storage, &small_font, title, 320);
            }
            else
                text_x_storage = x;
            MENU_PAGE *current_menu = menu_state.page;
            uint32 (*predicate)(void) = current_menu->items[index].enabled;
            uint32 enabled = predicate ? predicate() : 1;
            if (enabled)
            {
                current_menu = menu_state.page;
                uint32 text_x = text_x_storage;
                selected = current_menu->selected;
                /* with no selection the original link load aliases the page title */
                uint32 link = selected == -1 ? current_menu->title != NULL : current_menu->items[selected].target != NULL;
                const char *title = current_menu->items[index].title;
                menu_draw_label(title, text_x, y, index, (uint32)selected, 64, link != 0, &small_font);
            }
            else
            {
                uint32 text_x = text_x_storage;
                uint32 red = terrain.environment.text.red >> 1;
                uint32 green = terrain.environment.text.green >> 1;
                uint32 blue = terrain.environment.text.blue >> 1;
                current_menu = menu_state.page;
                const char *title = current_menu->items[index].title;
                hud_draw_text(title, &small_font, text_x, y, &draw->layers[1], 3, red, green, blue);
            }
            current_menu = menu_state.page;
            selected = current_menu->selected;
            if (index == (uint32)selected || current_menu->items[index].always_draw)
            {
                const MENU_DETAIL *detail = current_menu->items[index].detail;
                if (detail)
                {
                    const char *title = current_menu->items[index].title;
                    uint32 width = hud_text_width(&small_font, title);
                    current_menu = menu_state.page;
                    uint32 text_x = text_x_storage;
                    detail = current_menu->items[index].detail;
                    if (detail->draw)
                        detail->draw(text_x + width, y);
                    else if (detail->render)
                        detail->render(text_x + width, y);
                    else
                        detail->draw_frame();
                }
            }
            ++index;
            menu = menu_state.page;
            uint32 font_height = small_font.line_height;
            uint32 spacing = menu->spacing;
            count = menu->count;
            y += font_height + spacing;
        } while (index < count);
    }
    if (match_settings.flow.display_mode == 2)
    {
        if (!menu_vehicle_category(menu_state.page))
            return 0;
        AddPrim(draw->ordering, &packets->dividers[0]);
        AddPrim(draw->ordering, &packets->dividers[1]);
        AddPrim(draw->ordering, &packets->divider_mode);
        AddPrim(draw->ordering, &packets->portrait);
        AddPrim(draw->ordering, &packets->portrait_mode);
    }
    else
    {
        AddPrim(draw->ordering, &packets->overlay[0]);
        AddPrim(draw->ordering, &packets->overlay[1]);
        AddPrim(draw->ordering, &packets->overlay_mode);
    }
    return draw->ordering[0];
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004C73C(void)
{
    FUNCTION_MARKER(0x8004C73C, "SCUS_942.49");
    if (menu_state.entered)
    {
        settings_begin_edit();
    }
    uint32 leave_root = pad_inputs[0].pressed & 0x800;
    if (!leave_root)
    {
        uint32 mode = match_settings.flow.display_mode;
        uint32 elapsed = pad_inputs[0].idle_frames;
        leave_root = mode == 2 ? elapsed >= 0x4B0 : elapsed >= 0x708;
    }
    if (leave_root)
    {
        MENU_PAGE *menu = menu_state.page;
        if (menu == &menu_pages[PAGE_ROOT] && match_settings.flow.display_mode != 2)
        {
            pad_inputs[0].idle_frames = 0;
            match_settings.flow.display_mode = 0;
            w_u32(0x80089BFC, 0);
            return 0;
        }
    }
    MENU_PAGE *menu = menu_state.page;
    const MENU_ACTION *action = &menu->action;
    if (action->run)
        action->run();
    else if (action->update)
        action->update();
    else if (action->route)
        action->route();
    menu = menu_state.page;
    sint32 selected = menu->selected;
    uint32 selected_index = selected == -1 ? 0 : (uint32)selected;
    action = &menu->items[selected_index].action;
    if (action->run)
        action->run();
    else if (action->update)
        action->update();
    else if (action->route)
        action->route();
    else if (action->sound)
        action->sound();
    uint32 (*callback)(void);
    uint32 controller = menu_controller;
    PAD_INPUT *input = &pad_inputs[controller];
    uint32 sound;
    if (input->released & 0x40)
    {
        menu = menu_state.page;
        selected = menu->selected;
        selected_index = selected == -1 ? 0 : (uint32)selected;
        MENU_PAGE *target = menu->items[selected_index].target;
        if (!target)
            goto finish_navigation;
        uint32 changed = 0;
        if (target == &menu_pages[PAGE_START] && menu != &menu_pages[PAGE_WAIT_START])
        {
            changed = settings_changed();
        }
        if (changed && save_settings() != 1)
            goto finish_navigation;
        if (serial_get_role())
        {
            menu = menu_state.page;
            target = menu->items[selected_index].target;
            if (target == &menu_pages[PAGE_START] && menu != &menu_pages[PAGE_WAIT_START])
            {
                menu_pages[PAGE_WAIT_START].parent = menu;
                target = &menu_pages[PAGE_WAIT_START];
                goto switch_menu;
            }
        }
        menu = menu_state.page;
        target = menu->items[selected_index].target;
    switch_menu:
        menu_state.page = target;
        pad_poll(8);
        pad_poll(8);
        pad_poll(8);
        sound = 17;
        goto play_navigation_sound;
    }
    if ((input->pressed & 0x10) && menu_state.back_enabled)
    {
        menu = menu_state.page;
        MENU_PAGE *parent = menu->parent;
        if (!parent)
            goto finish_navigation;
        menu_state.page = parent;
        pad_poll(8);
        pad_poll(8);
        pad_poll(8);
        sound = 19;
        goto play_navigation_sound;
    }
    menu = menu_state.page;
    if (menu->selected == -1)
        goto finish_navigation;
    controller = menu_controller;
    uint32 pressed = pad_inputs[controller].pressed;
    if (pressed & 0x1000)
    {
        for (;;)
        {
            menu = menu_state.page;
            selected = menu->selected;
            uint32 raw_selected = (uint8)menu->selected;
            uint32 previous = selected ? raw_selected - 1 : menu->count - 1;
            menu->selected = (sint8)previous;
            menu = menu_state.page;
            selected = menu->selected;
            callback = menu->items[selected].enabled;
            if (!callback || callback())
                break;
        }
    }
    else
    {
        if (!(pressed & 0x4000))
            goto finish_navigation;
        do
        {
            menu = menu_state.page;
            uint32 count = menu->count;
            selected = menu->selected;
            uint32 raw_selected = (uint8)menu->selected;
            menu->selected = selected == (sint32)(count - 1) ? 0 : (sint8)(raw_selected + 1);
            menu = menu_state.page;
            selected = menu->selected;
            callback = menu->items[selected].enabled;
        } while (callback && !callback());
    }
    sound = 18;
play_navigation_sound:
    object_create(22, &(const SOUND_SPAWN){.sample = sound, .flags = 0});
finish_navigation:
    menu = menu_state.page;
    if (menu == &menu_pages[PAGE_START])
        match_settings.flow.requested_mode = 3;
    else
    {
        uint32 mode = match_settings.flow.display_mode;
        if (mode == 2)
            goto check_demo_timeout;
        if (menu == &menu_pages[PAGE_ROOT] && (pad_inputs[0].buttons & 0xF) == 15)
        {
            match_settings.flow.requested_mode = 4;
            goto check_finish;
        }
        if (match_settings.flow.display_mode != 2)
            goto check_finish;
    check_demo_timeout:
        menu = menu_state.page;
        if (menu == &menu_pages[PAGE_ROOT])
        {
            mode = match_settings.flow.display_mode;
            uint32 elapsed = pad_inputs[0].idle_frames;
            if (mode == 2 ? elapsed >= 0x4B0 : elapsed >= 0x708)
                match_settings.flow.requested_mode = 1;
        }
    }
check_finish:
    if (match_settings.flow.requested_mode)
    {
        pad_inputs[0].idle_frames = 0;
        menu_state.page = &menu_pages[PAGE_ROOT];
        menu_controller = 0;
        assets.displayed_vehicle = 0xFFFFFFFF;
        match_settings.flow.display_mode = 0;
        w_u32(0x80089BFC, 0);
        menu_state.entered = 1;
        return 1;
    }
    menu = menu_state.page;
    selected = menu->selected;
    if (selected != -1 && menu->items[selected].enabled)
    {
        for (;;)
        {
            selected = menu->selected;
            callback = menu->items[selected].enabled;
            if (callback())
                break;
            menu = menu_state.page;
            uint32 count = menu->count;
            selected = menu->selected;
            uint32 raw_selected = (uint8)menu->selected;
            menu->selected = selected == (sint32)(count - 1) ? 0 : (sint8)(raw_selected + 1);
            menu = menu_state.page;
            selected = menu->selected;
            if (!menu->items[selected].enabled)
                break;
        }
    }
    if (match_settings.flow.display_mode == 2)
    {
        if (menu_state.entered)
            menu_state.previous = NULL;
        menu = menu_state.page;
        if (menu_vehicle_category(menu))
        {
            if (!menu_state.preview_active)
            {
                match_settings.layouts[0] = 1;
                sub_80057750(0);
                frame_configure_views();
                frame_init_hud_packets(&frame_packets[0]);
                frame_init_hud_packets(&frame_packets[1]);
                menu_state.preview_active = 1;
            }
            menu = menu_state.page;
            uint32 player;
            if (menu_vehicle_category(menu) == 1)
                player = menu_controller;
            else
            {
                uint32 local = menu_settings.local_players;
                uint32 remote = menu_settings.remote_players;
                uint32 opponent = menu_state.opponent;
                player = local + remote + opponent;
            }
            uint32 vehicle = menu_settings.vehicle_types[player];
            if (vehicle >= 14)
                draft_unimplemented("Invalid menu portrait");
            if (assets.displayed_vehicle != vehicle)
            {
                tim_upload(assets.menu.portraits[vehicle]);
                assets.displayed_vehicle = vehicle;
            }
        }
        else
        {
            if (menu_state.preview_active)
            {
                match_settings.layouts[0] = 0;
                sub_80057750(0);
                frame_configure_views();
                frame_init_hud_packets(&frame_packets[0]);
                frame_init_hud_packets(&frame_packets[1]);
                menu_state.preview_active = 0;
            }
            MENU_PAGE *previous_menu = menu_state.previous;
            menu = menu_state.page;
            if (previous_menu == menu)
                goto finish;
            frame_render.cameras[0].vehicle = 0;
            sint32 angle = (sint32)match_random() % 4096;
            uint32 radius = (uint32)((sint32)match_random() % 5976 + 1024);
            sint32 height = (sint32)match_random() % 1024 - 2048;
            uint32 position[3];
            uint32 sine = sub_8005AF24((uint32)angle);
            position[0] = (uint32)((sint32)(radius * sine + 2048) >> 12);
            uint32 cosine = sub_8005AFF4((uint32)angle);
            position[1] = (uint32)height;
            position[2] = (uint32)((sint32)(radius * cosine + 2048) >> 12);
            uint32 target[3] = {0, 0, 0};
            camera_look_at(&frame_render.cameras[0], position, target);
        }
        MENU_PAGE *previous_menu = menu_state.previous;
        menu = menu_state.page;
        if (previous_menu != menu)
            menu_state.previous = menu;
    }
finish:
{
    uint32 entered = menu_state.entered;
    if (entered)
        menu_state.entered = 0;
    return entered;
}
}
