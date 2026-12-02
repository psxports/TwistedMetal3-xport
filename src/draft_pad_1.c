#include "game_draft_support.h"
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
    uint32 pause_renderer;
    uint32 peer_pause_address = DRAFT_LOCAL_ADDRESS(&peer_pause, sizeof(peer_pause));
    uint32 local_clock_address = DRAFT_LOCAL_ADDRESS(&local_clock, sizeof(local_clock));
    uint32 peer_clock_address = DRAFT_LOCAL_ADDRESS(&peer_clock, sizeof(peer_clock));
    uint32 local_checksum_address = DRAFT_LOCAL_ADDRESS(&local_checksum, sizeof(local_checksum));
    uint32 peer_checksum_address = DRAFT_LOCAL_ADDRESS(&peer_checksum, sizeof(peer_checksum));
    uint32 pause_renderer_address = DRAFT_LOCAL_ADDRESS(&pause_renderer, sizeof(pause_renderer));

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
    sub_8003E660();
    sub_80044018();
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
    uint32 audio_mode = r_u32(0x800d2eec);
    loading_environment = 2;
    sub_800408A4(audio_mode);
    sub_80043584();
    sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
    sub_80040898(r_u32(0x800d2ee8));
    uint32 startup_record = 0x800d1dc0;
    do
    {
        w_u32(startup_record + 96, 0);
        w_u32(startup_record + 100, 3);
        startup_index += 1;
        startup_record += 108;
    } while ((sint32)startup_index < 5);

    for (;;)
    {
        sub_8004352C();
        sub_8003E7D4();
        DrawSync(0);
        sub_8004A66C();
        if (r_u32(0x800d2f5c) != 0xffffffff)
        {
            sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
            sub_800408A4(16);
            sub_800562C0(r_u32(0x800d2f5c), 0);
            sub_800408A4(r_u32(0x800d2eec));
            sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
            w_u32(0x800d2f5c, 0xffffffff);
            w_u32(0x800d2f18, 0);
            uint32 saved_state = sub_80049EE8();
            sub_80040238(0x8007ed3c, saved_state, 0);
            DISPENV display_environment;
            SetDefDispEnv(&display_environment, 0, 0, 320, 240);
            uint32 screen_x = r_u16(0x800d2ee0);
            uint32 screen_y = r_u16(0x800d2ee4);
            display_environment.screen.w = 256;
            display_environment.screen.h = 256;
            display_environment.screen.x = screen_x;
            display_environment.screen.y = screen_y;
            PutDispEnv(&display_environment);
            DrawSync(0);
            saved_state = sub_80049EE8();
            sub_80048448(saved_state);
        }
        sub_80044D64();
        if (r_u32(0x800d2f24) != 0)
        {
            sub_80039F84(0, 240, 1024, 272, 0, 0, 0);
            sub_80039F84(640, 0, 384, 512, 0, 0, 0);
            uint32 saved_state = sub_80049EE8();
            uint32 environment_index = loading_environment;
            sub_80040238(0x8007ed34 + (environment_index << 3), saved_state, 0);
            sub_80039F84(0, 0, 1024, 512, 0, 0, 0);
            saved_state = sub_80049EE8();
            sub_80048448(saved_state);
            loading_environment = 1;
            sub_80048BAC();
        }
        sub_80049FC4();
        sub_800408A4(r_u32(0x800d2eec));
        if (r_u32(0x800d2f2c) == 0)
        {
            uint32 previous = sub_800435F0();
            uint32 parameter = r_u32(0x800d2e9c);
            sub_800435FC(2, 0x8003a014, previous + parameter - 8, parameter);
        }
        else
        {
            uint32 parameter;
            if (r_u32(0x800d2f20) == 2)
                parameter = 8;
            else
                parameter = r_u32(0x800d2e9c);
            sub_800435FC(1, 0x8003a048, parameter);
        }
        sub_800407B0();
        uint32 state_player = 0;
        if ((sint32)r_u32(0x800d2e88) > 0)
        {
            uint32 source = 0x800d2e88;
            uint32 destination = 0x800d1dc0;
            do
            {
                w_u32(destination + 92, 0);
                uint32 value = r_u32(source + 384);
                source += 144;
                ++state_player;
                w_u32(destination + 100, value);
                uint32 count = r_u32(0x800d2e88);
                destination += 108;
                if ((sint32)state_player >= (sint32)count)
                    break;
            } while (1);
        }
        sub_8003DA08(0x8008acc8);
        sub_80041B8C();
        sub_8002C334();
        sub_800157E8();
        sub_80012E48();
        sub_800452C4();
        if (r_u32(0x800d2e8c) != 0)
        {
            sub_800473BC(0, 5);
            if (sub_80047C44(r_u32(0x800d2e90), 0) == 0)
            {
                for (uint32 screen = 0; screen < 2; ++screen)
                {
                    DRAWENV draw_environment;
                    SetDefDrawEnv(&draw_environment, screen * 320, 0, 320, 240);
                    PutDrawEnv(&draw_environment);
                    uint32 renderer = sub_8003DB80(0x8008acc8);
                    for (uint32 index = 0; index < 3; ++index)
                    {
                        uint32 packet = renderer + 0x20bc4 + index * 4;
                        uint32 packet_tag = r_u32(packet);
                        uint32 head_tag = r_u32(renderer + 88);
                        w_u32(packet, (packet_tag & 0xff000000) | (head_tag & 0x00ffffff));
                        head_tag = r_u32(renderer + 88);
                        w_u32(renderer + 88, (head_tag & 0xff000000) | (packet & 0x00ffffff));
                    }
                    uint32 colour_address = r_u32(0x80089cbc);
                    uint32 red = r_u8(colour_address + 3);
                    uint32 glyph_height = r_u8(0x8007f018);
                    uint32 green = r_u8(colour_address + 4);
                    uint32 y = 120 - (glyph_height >> 1) - glyph_height;
                    uint32 blue = r_u8(colour_address + 5);
                    sub_80049284(0x800881c0, 0x8007f004, 160, y, renderer, renderer + 88, 22, red, green, blue, 2u, 2u);
                    colour_address = r_u32(0x80089cbc);
                    red = r_u8(colour_address + 3);
                    glyph_height = r_u8(0x8007f018);
                    green = r_u8(colour_address + 4);
                    y = (glyph_height >> 1) + 120;
                    blue = r_u8(colour_address + 5);
                    sub_80049284(0x800881cc, 0x8007f004, 160, y, renderer, renderer + 88, 22, red, green, blue, 2u, 2u);
                    sub_8004D344(renderer, 0x80089984);
                    DrawOTag((uint32 *)psx_addr(renderer + 0x2054, sizeof(uint32)));
                    DrawSync(0);
                }
                for (;;)
                {
                    /* keep cancellation responsive while waiting for a peer */
                    VSync(0);
                    if (sub_80047C44(r_u32(0x800d2e90), 0) != 0)
                        break;
                    if (r_u32(0x800d2f1c) != 0)
                        break;
                    sub_8003EDC0(0x800d1d00, 8);
                    if ((r_u16(0x800d1d08) & 16) != 0)
                    {
                        uint32 cancellation = r_u32(0x800d2ef4) != 0 ? 1 : 4;
                        w_u32(0x800d2f1c, cancellation);
                    }
                }
            }
            sub_800473BC(1, 0x8007ea0c, 5u);
        }
        sub_8003EDC0(0x800d1d00, 8);
        sub_8003EDC0(0x800d1d00, 8);
        sub_8003EDC0(0x800d1d00, 8);
        uint32 player_count = r_u32(0x800d2e88);
        uint32 last_packet = 0x800d1d00 + (player_count - 1) * 24;
        sint8 last_identifier = r_s8(last_packet + 14);
        if (last_identifier != -1 && (sint32)player_count > 0)
        {
            uint32 player = 0;
            uint32 packet = 0x800d1d00;
            do
            {
                uint32 identifier = r_u8(packet + 14);
                w_u8(0x80089788 + player, identifier);
                uint32 count = r_u32(0x800d2e88);
                ++player;
                packet += 24;
                if ((sint32)player >= (sint32)count)
                    break;
            } while (1);
        }
        if (r_u32(0x800d2f20) != 0 || r_u32(0x800d2e8c) != 0)
        {
            sub_8003E6D8();
        }
        if ((sint32)r_u32(0x800d2e88) > 0)
        {
            uint32 player = 0;
            uint32 record = 0x800d2e88;
            do
            {
                uint32 enabled = 0;
                if (r_u32(0x800d2f18) == 3)
                    enabled = r_u32(record + 0x178) != 0;
                sub_8003E728(player, enabled);
                uint32 count = r_u32(0x800d2e88);
                ++player;
                record += 144;
                if ((sint32)player >= (sint32)count)
                    break;
            } while (1);
        }
        peer_pause = 0;
        sub_800434F0();
        uint32 main_cancellation = r_u32(0x800d2f1c);
        w_u32(0x80089780, 0);
        uint32 main_render_this_iteration = 1;
        if (main_cancellation == 0)
        {
            for (;;)
            {
                if (main_render_this_iteration != 0)
                {
                    uint32 renderer = sub_8003DB80(0x8008acc8);
                    pause_renderer = renderer;
                }
                sub_8003EDC0(0x800d1d00, 4);
                if (r_u32(0x800d2f20) == 0)
                {
                    uint32 mode = r_u32(0x800d2f18);
                    if (mode - 1 < 2)
                    {
                        uint32 pressed = r_u16(0x800d1d08) & 0x800;
                        if (pressed != 0 || (mode == 1 && r_u32(0x800d1d10) >= 1800))
                        {
                            if (r_u32(0x800d2ef4) != 0)
                            {
                                if (pressed != 0)
                                    w_u32(0x800d2f20, 1);
                                else
                                    w_u32(0x800d2f1c, 1);
                            }
                            else
                            {
                                w_u32(0x800d2f1c, 4);
                            }
                            uint32 buttons = r_u16(0x800d1d08);
                            w_u32(0x800d1d10, 0);
                            w_u16(0x800d1d08, buttons & 0xf7ff);
                        }
                    }
                    else
                    {
                        uint32 count = r_u32(0x800d2e88);
                        if ((sint32)count > 0)
                        {
                            uint32 player = 0;
                            uint32 packet = 0x800d1d00;
                            do
                            {
                                uint32 changed = r_u16(packet + 8) & 0x800;
                                if (changed == 0)
                                {
                                    sint8 saved = r_s8(0x80089788 + player);
                                    sint8 current = r_s8(packet + 14);
                                    if (saved != current)
                                        changed = 1;
                                    else if (r_u32(packet + 20) >= 10)
                                        changed = 1;
                                }
                                if (changed != 0 && r_u32(0x800d2f18) == 3)
                                {
                                    w_u32(0x800d2f14, player + 1);
                                    break;
                                }
                                ++player;
                                packet += 24;
                                if ((sint32)player >= (sint32)count)
                                    break;
                            } while (1);
                        }
                    }
                }
                if (r_u32(0x800d2e8c) != 0 && r_u32(0x800d2f18) == 3)
                {
                    uint32 first_check = sub_80039FC8();
                    local_clock = first_check;
                    uint32 second_check = sub_8003A008();
                    local_checksum = second_check;
                    for (;;)
                    {
                        /* original receive-ownership repair: TM3-MAIN-SERIAL-001 */
                        uint32 serial_role = r_u32(0x800D3470);
                        uint32 success = sub_80047630(0x800d2f14, 4, peer_pause_address, 4);
                        if (success != 0 && (serial_role == 1 || serial_role == 2) && r_u32(0x800d2f14) == 0 && peer_pause == 0)
                        {
                            uint32 local_count = r_u32(0x800d2e88);
                            uint32 other_count = r_u32(0x800d2e8c);
                            success = sub_80047630(0x800d1d00, local_count * 24, 0x800d1d00 + local_count * 24, other_count * 24);
                            if (success != 0)
                            {
                                success = sub_80047630(local_clock_address, 4, peer_clock_address, 4);
                                if (success != 0)
                                    success = sub_80047630(local_checksum_address, 4, peer_checksum_address, 4);
                            }
                        }
                        else
                        {
                            success = 0;
                        }
                        if (success == 0)
                        {
                            if (r_u32(0x800d2f1c) != 0)
                                break;
                            uint32 other_changed = peer_pause;
                            uint32 result = sub_80039EC0(pause_renderer_address, other_changed);
                            if (result == 5)
                            {
                                uint32 cancellation = r_u32(0x800d2ef4) != 0 ? 1 : 4;
                                w_u32(0x800d2f1c, cancellation);
                            }
                            continue;
                        }
                        if (r_u32(0x800d2f1c) != 0)
                            break;
                        uint32 received = peer_clock;
                        uint32 sent = local_clock;
                        if (received != sent)
                        {
                            sub_8004664C(1);
                        }
                        else
                        {
                            received = peer_checksum;
                            sent = local_checksum;
                            if (received != sent)
                                sub_8004664C(2);
                        }
                        break;
                    }
                }
                else if (r_u32(0x800d2f14) != 0)
                {
                    uint32 result = sub_80039EC0(pause_renderer_address, 0);
                    if (result == 5)
                    {
                        uint32 cancellation = r_u32(0x800d2ef4) != 0 ? 1 : 4;
                        w_u32(0x800d2f1c, cancellation);
                    }
                }
                sub_8004AA74();
                if ((sint32)r_u32(0x800d2e88) > 0)
                {
                    uint32 player = 0;
                    uint32 packet = 0x800d1d00;
                    uint32 record = 0x800d1dc0;
                    do
                    {
                        sub_8003F24C(record, packet);
                        packet += 24;
                        uint32 count = r_u32(0x800d2e88);
                        ++player;
                        record += 108;
                        if ((sint32)player >= (sint32)count)
                            break;
                    } while (1);
                }
                sub_80040F1C();
                sub_8003AEBC();
                sub_80041BE0();
                if (main_render_this_iteration == 0)
                {
                    VSync(0);
                }
                else
                {
                    sub_8003DCCC();
                    sub_8003DF8C();
                }
                uint32 main_special_mode = r_u32(0x800d2f20);
                if (main_special_mode != 0)
                {
                    sub_8004C73C();
                }
                else if ((sint32)r_u32(0x800d2e88) > 0)
                {
                    uint32 player = 0;
                    uint32 packet = 0x800d1d00;
                    uint32 record = 0x800d1dc0;
                    uint32 game_record = 0x800d2e88;
                    do
                    {
                        if ((r_u16(packet + 8) & 0x100) != 0)
                        {
                            uint32 selection = r_u32(record + 100) + 1;
                            w_u32(record + 100, selection);
                            if (selection >= 4)
                                w_u32(record + 100, 0);
                            w_u32(record + 96, 1);
                        }
                        else
                        {
                            w_u32(record + 96, 0);
                        }
                        uint32 selection = r_u32(record + 100);
                        record += 108;
                        packet += 24;
                        ++player;
                        w_u32(game_record + 384, selection);
                        uint32 count = r_u32(0x800d2e88);
                        game_record += 144;
                        if ((sint32)player >= (sint32)count)
                            break;
                    } while (1);
                }
                if (main_special_mode == 0 && r_u32(0x800d2f18) - 1 < 2)
                {
                    uint32 toggle_render = 0;
                    uint32 player = 0;
                    if ((sint32)r_u32(0x800d2e88) > 0)
                    {
                        uint32 packet = 0x800d1d00;
                        uint32 record = 0x800d1dc0;
                        do
                        {
                            uint32 selected = r_u32(record + 104);
                            if (selected == 0)
                            {
                                if ((r_u16(packet + 8) & 12) != 0)
                                {
                                    uint32 first = r_u32(0x800d3418);
                                    w_u32(record + 96, 1);
                                    w_u32(record + 104, first);
                                }
                            }
                            else
                            {
                                uint32 length = r_u32(0x800d340c);
                                uint32 index = 0;
                                if ((sint32)length > 0)
                                {
                                    do
                                    {
                                        if (selected == r_u32(0x800d3418 + index * 4))
                                            break;
                                        ++index;
                                    } while ((sint32)index < (sint32)length);
                                }
                                if ((r_u16(packet + 8) & 4) != 0)
                                {
                                    --index;
                                    if ((sint32)index < 0)
                                        index = r_u32(0x800d340c) - 1;
                                }
                                if ((r_u16(packet + 8) & 8) != 0)
                                {
                                    length = r_u32(0x800d340c);
                                    ++index;
                                    if ((sint32)index >= (sint32)length)
                                        index = 0;
                                }
                                uint32 previous = r_u32(record + 104);
                                uint32 next = r_u32(0x800d3418 + index * 4);
                                if (previous != next)
                                {
                                    w_u32(record + 104, next);
                                    w_u32(record + 96, 1);
                                }
                            }
                            if ((r_u16(packet) & 2) != 0)
                                w_u32(record + 92, r_u32(record + 92) - 16);
                            if ((r_u16(packet) & 1) != 0)
                                w_u32(record + 92, r_u32(record + 92) + 16);
                            if ((r_u16(packet) & 0x8000) != 0)
                            {
                                VSync(0);
                                VSync(0);
                                VSync(0);
                            }
                            uint32 buttons = r_u16(packet);
                            if ((buttons & 0x2000) != 0)
                                toggle_render = 1;
                            if ((buttons & 0x4000) != 0)
                            {
                                sub_800407B0();
                                do
                                {
                                    VSync(0);
                                    sub_8003EDC0(0x800d1d00, 8);
                                    VSync(0);
                                } while ((r_u16(packet) & 0x4000) != 0);
                            }
                            packet += 24;
                            uint32 count = r_u32(0x800d2e88);
                            ++player;
                            record += 108;
                            if ((sint32)player >= (sint32)count)
                                break;
                        } while (1);
                    }
                    if (toggle_render != 0 && main_render_this_iteration != 0)
                        main_render_this_iteration = 0;
                    else
                        main_render_this_iteration = 1;
                }
                sub_800459B8();
                uint32 iteration = r_u32(0x80089780);
                uint32 cancellation = r_u32(0x800d2f1c);
                w_u32(0x80089780, iteration + 1);
                /* repeat the inner loop only when cancellation is zero */
                if (cancellation != 0)
                    break;
            }
        }
        sub_800407B0();
        nullsub_6();
    }
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004D838(uint32 frame)
{
    FUNCTION_MARKER(0x8004D838, "SCUS_942.49");
    uint32 text_x_storage;
    for (uint32 packet = 0; packet != 3; ++packet)
    {
        uint32 address = frame + 134084 + 4 * packet;
        uint32 tag = r_u32(address);
        uint32 head = r_u32(frame + 88);
        w_u32(address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(frame + 88);
        w_u32(frame + 88, (head & 0xFF000000) | (address & 0xFFFFFF));
    }
    uint32 menu = r_u32(0x80089BE4);
    sint32 title_y = r_s16(menu + 4);
    if (menu == 0x8007FF14)
    {
        uint32 record = 0x800D3920;
        do
        {
            uint32 red = r_u8(record);
            uint32 target_red = r_u8(record + 3);
            if (red == target_red)
            {
                uint32 green = r_u8(record + 1);
                uint32 target_green = r_u8(record + 4);
                if (green == target_green)
                {
                    uint32 blue = r_u8(record + 2);
                    uint32 target_blue = r_u8(record + 5);
                    if (blue == target_blue)
                    {
                        sint32 random = (sint32)sub_80039FD4();
                        uint32 palette = 0x80080C04 + (uint32)(random % 8) * 3;
                        uint32 color = r_u8(palette);
                        w_u8(record + 3, color);
                        color = r_u8(palette + 1);
                        w_u8(record + 4, color);
                        color = r_u8(palette + 2);
                        target_red = r_u8(record + 3);
                        w_u8(record + 5, color);
                        red = r_u8(record);
                        sint32 difference = (sint32)target_red - (sint32)red;
                        for (uint32 channel = 0; channel != 3; ++channel)
                        {
                            if (channel != 0)
                            {
                                uint32 target = r_u8(record + channel + 3);
                                uint32 current = r_u8(record + channel);
                                difference = (sint32)target - (sint32)current;
                            }
                            uint32 mode = r_u32(0x800D2F20);
                            sint32 factor = mode == 2 ? 204 : 136;
                            sint32 velocity = (difference * factor + 2048) >> 12;
                            uint32 velocity_address = record + 8 + 4 * channel;
                            w_u32(velocity_address, (uint32)velocity);
                            if (r_u32(velocity_address) == 0)
                            {
                                uint32 target = r_u8(record + channel + 3);
                                uint32 current = r_u8(record + channel);
                                difference = (sint32)target - (sint32)current;
                                sint32 direction = (difference > 0) - (difference < 0);
                                w_u32(velocity_address, (uint32)direction);
                            }
                        }
                    }
                }
            }
            for (uint32 channel = 0; channel != 3; ++channel)
            {
                uint32 current = r_u8(record + channel);
                uint32 target = r_u8(record + channel + 3);
                uint32 velocity_address = record + 8 + 4 * channel;
                uint32 velocity = r_u32(velocity_address);
                sint32 difference = (sint32)current - (sint32)target;
                uint32 distance = difference < 0 ? (uint32)-difference : (uint32)difference;
                uint32 sign = 0 - (velocity >> 31);
                uint32 magnitude = (velocity ^ sign) - sign;
                if ((sint32)distance < (sint32)magnitude)
                    w_u8(record + channel, target);
                else
                {
                    uint32 increment = r_u8(velocity_address);
                    w_u8(record + channel, current + increment);
                }
            }
            record += 20;
        } while (record < 0x800D3970);
        uint32 color = r_u8(0x800D3920);
        uint32 background_tag = r_u32(frame + 134136);
        w_u8(frame + 134140, color);
        color = r_u8(0x800D3921);
        w_u8(frame + 134141, color);
        color = r_u8(0x800D3922);
        w_u8(frame + 134142, color);
        color = r_u8(0x800D3934);
        w_u8(frame + 134152, color);
        color = r_u8(0x800D3935);
        w_u8(frame + 134153, color);
        color = r_u8(0x800D3936);
        w_u8(frame + 134154, color);
        color = r_u8(0x800D3948);
        w_u8(frame + 134164, color);
        uint32 head = r_u32(frame + 134088);
        color = r_u8(0x800D3949);
        background_tag = (background_tag & 0xFF000000) | (head & 0xFFFFFF);
        w_u8(frame + 134165, color);
        color = r_u8(0x800D394A);
        head = r_u32(frame + 134088);
        w_u8(frame + 134166, color);
        color = r_u8(0x800D395C);
        head = (head & 0xFF000000) | ((frame + 134136) & 0xFFFFFF);
        w_u8(frame + 134176, color);
        color = r_u8(0x800D395D);
        w_u8(frame + 134177, color);
        uint32 end_tag = r_u32(frame + 134188);
        color = r_u8(0x800D395E);
        w_u32(frame + 134088, head);
        uint32 end_head = r_u32(frame + 134088);
        w_u32(frame + 134136, background_tag);
        end_tag = (end_tag & 0xFF000000) | (head & 0xFFFFFF);
        end_head = (end_head & 0xFF000000) | ((frame + 134188) & 0xFFFFFF);
        w_u32(frame + 134188, end_tag);
        w_u8(frame + 134178, color);
        w_u32(frame + 134088, end_head);
    }
    else if (r_u32(menu))
    {
        uint32 center = 160;
        if (r_u32(0x800D2F20) == 2 && sub_8004C6C0(menu))
            center = 240;
        uint32 current_menu = r_u32(0x80089BE4);
        uint32 title = r_u32(current_menu);
        uint32 title_width = sub_80049238(&text_x_storage, 0x8007F11C, title, 2 * center);
        uint32 title_x = text_x_storage;
        uint32 world = r_u32(0x80089CBC);
        current_menu = r_u32(0x80089BE4);
        uint32 red = r_u8(world + 6);
        uint32 green = r_u8(world + 7);
        uint32 blue = r_u8(world + 8);
        title = r_u32(current_menu);
        uint32 edge_y = (uint32)title_y - 1;
        sub_80049284(title, 0x8007F11C, title_x, (uint32)title_y, frame, frame + 134088, 18, red, green, blue, 1u, 1u);

        title_x = (uint16)text_x_storage;
        w_u16(frame + 134238, edge_y - 2);
        w_u16(frame + 134246, edge_y - 2);
        uint32 left = title_x - 12;
        uint32 right = title_x + title_width + 12;
        w_u16(frame + 134236, left);
        w_u16(frame + 134244, right);
        w_u16(frame + 134252, left);
        uint32 height = r_u8(0x8007F130);
        uint32 first_left = r_u16(frame + 134236);
        w_u16(frame + 134260, right);
        w_u16(frame + 134254, edge_y + ((height + 4) >> 1) - 2);
        height = r_u8(0x8007F130);
        w_u16(frame + 134272, left);
        w_u16(frame + 134262, edge_y + ((height + 4) >> 1) - 2);
        height = r_u8(0x8007F130);
        w_u16(frame + 134280, right);
        w_u16(frame + 134274, edge_y + ((height + 4) >> 1) - 2);
        height = r_u8(0x8007F130);
        w_u16(frame + 134288, left);
        w_u16(frame + 134282, edge_y + ((height + 4) >> 1) - 2);
        height = r_u8(0x8007F130);
        w_u16(frame + 134296, right);
        uint32 half_height = (height + 4) >> 1;
        w_u16(frame + 134290, edge_y + half_height - 2 + half_height);
        uint32 edge_left = r_u16(frame + 134236);
        height = r_u8(0x8007F130);
        uint32 edge_right = r_u16(frame + 134260);
        w_u16(frame + 134322, 1);
        w_u16(frame + 134316, edge_left - 1);
        uint32 edge_top = r_u16(frame + 134238);
        w_u16(frame + 134320, edge_right - first_left + 1);
        edge_left = r_u16(frame + 134316);
        uint32 edge_width = r_u16(frame + 134320);
        w_u16(frame + 134318, edge_top - 1);
        half_height = (height + 4) >> 1;
        w_u16(frame + 134298, edge_y + half_height - 2 + half_height);
        w_u16(frame + 134332, edge_left + edge_width);

        uint32 background_tag = r_u32(frame + 134228);
        uint32 head_low = r_u32(frame + 134088);
        uint32 head_high = r_u32(frame + 134088);
        uint32 middle_tag = r_u32(frame + 134264);
        uint32 saved_top = r_u16(frame + 134318);
        uint32 title_top = r_u16(frame + 134238);
        edge_width = r_u16(frame + 134320);
        edge_left = r_u16(frame + 134316);
        background_tag = (background_tag & 0xFF000000) | (head_low & 0xFFFFFF);
        uint32 background_head = (head_high & 0xFF000000) | ((frame + 134228) & 0xFFFFFF);
        middle_tag = (middle_tag & 0xFF000000) | (background_head & 0xFFFFFF);
        uint32 lower_bottom = r_u16(frame + 134298);
        uint32 bottom_tag = r_u32(frame + 134300);
        w_u16(frame + 134334, saved_top);
        uint32 upper_bottom = r_u16(frame + 134290);
        w_u16(frame + 134336, 1);
        w_u16(frame + 134354, 1);
        w_u32(frame + 134088, background_head);
        w_u16(frame + 134352, edge_width);
        w_u16(frame + 134364, edge_left);
        w_u16(frame + 134368, 1);
        w_u32(frame + 134228, background_tag);
        w_u32(frame + 134264, middle_tag);
        height = lower_bottom - title_top + 1;
        uint32 first_x = r_u16(frame + 134236);
        w_u16(frame + 134338, height);
        edge_top = r_u16(frame + 134318);
        height = r_u16(frame + 134338);
        w_u16(frame + 134350, upper_bottom);
        w_u16(frame + 134348, first_x);
        uint32 middle_head = r_u32(frame + 134088);
        w_u16(frame + 134366, edge_top + 1);
        w_u16(frame + 134370, height);
        middle_head = (middle_head & 0xFF000000) | ((frame + 134264) & 0xFFFFFF);
        w_u32(frame + 134088, middle_head);
        uint32 bottom_head = r_u32(frame + 134088);
        bottom_tag = (bottom_tag & 0xFF000000) | (middle_head & 0xFFFFFF);
        w_u32(frame + 134300, bottom_tag);
        bottom_head = (bottom_head & 0xFF000000) | ((frame + 134300) & 0xFFFFFF);
        w_u32(frame + 134088, bottom_head);
        uint32 edge_packet = frame + 134308;
        for (uint32 edge = 0; edge != 4; ++edge)
        {
            uint32 tag = r_u32(edge_packet);
            uint32 head = r_u32(frame + 134088);
            w_u32(edge_packet, (tag & 0xFF000000) | (head & 0xFFFFFF));
            head = r_u32(frame + 134088);
            w_u32(frame + 134088, (head & 0xFF000000) | (edge_packet & 0xFFFFFF));
            edge_packet += 16;
        }
    }
    menu = r_u32(0x80089BE4);
    sint32 selected = r_s8(menu + 21);
    uint32 help_index = selected == -1 ? 0 : (uint32)selected;
    uint32 help = r_u32(menu + 28 * help_index + 32);
    if (help)
        sub_8004D344(frame, help);
    menu = r_u32(0x80089BE4);
    uint32 count = r_u8(menu + 20);
    uint32 y = (uint32)r_s16(menu + 8);
    if (count)
    {
        uint32 index = 0;
        uint32 row_offset = 0;
        do
        {
            sint32 x = r_s16(menu + 6);
            if (x == -1)
            {
                uint32 title = r_u32(menu + row_offset + 24);
                sub_80049238(&text_x_storage, 0x8007F004, title, 320);
            }
            else
                text_x_storage = x;
            uint32 current_menu = r_u32(0x80089BE4);
            uint32 predicate = r_u32(current_menu + row_offset + 48);
            uint32 enabled = predicate == 0 ? 1 : draft_indirect(predicate, 0u);
            if (enabled)
            {
                current_menu = r_u32(0x80089BE4);
                uint32 text_x = text_x_storage;
                selected = r_s8(current_menu + 21);
                sint32 link_index = r_s8(current_menu + 21);
                uint32 link = r_u32(current_menu + 28 * (uint32)link_index + 28);
                uint32 title = r_u32(current_menu + row_offset + 24);
                sub_8004D628(title, text_x, y, index, (uint32)selected, 64, link != 0, 0x8007F004, frame);
            }
            else
            {
                uint32 text_x = text_x_storage;
                uint32 world = r_u32(0x80089CBC);
                uint32 red = r_u8(world + 3) >> 1;
                uint32 green = r_u8(world + 4) >> 1;
                uint32 blue = r_u8(world + 5) >> 1;
                current_menu = r_u32(0x80089BE4);
                uint32 title = r_u32(current_menu + row_offset + 24);
                sub_80049284(title, 0x8007F004, text_x, y, frame, frame + 134088, 3, red, green, blue);
            }
            current_menu = r_u32(0x80089BE4);
            selected = r_s8(current_menu + 21);
            if (index == (uint32)selected || r_u32(current_menu + row_offset + 40))
            {
                uint32 detail = r_u32(current_menu + row_offset + 44);
                if (detail)
                {
                    uint32 title = r_u32(current_menu + row_offset + 24);
                    uint32 width = sub_80049130(0x8007F004, title);
                    current_menu = r_u32(0x80089BE4);
                    uint32 text_x = text_x_storage;
                    detail = r_u32(current_menu + row_offset + 44);
                    draft_indirect(detail, 3u, frame, text_x + width, y);
                }
            }
            row_offset += 28;
            ++index;
            menu = r_u32(0x80089BE4);
            uint32 font_height = r_u8(0x8007F018);
            uint32 spacing = r_u8(menu + 10);
            count = r_u8(menu + 20);
            y += font_height + spacing;
        } while (index < count);
    }
    uint32 mode = r_u32(0x800D2F20);
    uint32 packet_offsets[5];
    uint32 packet_count;
    if (mode == 2)
    {
        menu = r_u32(0x80089BE4);
        uint32 category = sub_8004C6C0(menu);
        if (category == 0)
            return category;
        packet_offsets[0] = 134696;
        packet_offsets[1] = 134732;
        packet_offsets[2] = 134768;
        packet_offsets[3] = 134668;
        packet_offsets[4] = 134688;
        packet_count = 5;
    }
    else
    {
        packet_offsets[0] = 134096;
        packet_offsets[1] = 134112;
        packet_offsets[2] = 134128;
        packet_count = 3;
    }
    uint32 head = 0;
    for (uint32 packet = 0; packet != packet_count; ++packet)
    {
        uint32 address = frame + packet_offsets[packet];
        uint32 tag = r_u32(address);
        if (packet == 0)
            head = r_u32(frame + 88);
        w_u32(address, (tag & 0xFF000000) | (head & 0xFFFFFF));
        head = r_u32(frame + 88);
        head = (head & 0xFF000000) | (address & 0xFFFFFF);
        w_u32(frame + 88, head);
    }
    return head;
}

/* Unverified draft; TODO items require later review */
uint32 sub_8004C73C(void)
{
    FUNCTION_MARKER(0x8004C73C, "SCUS_942.49");
    if (r_u32(0x80089C00))
    {
        uint32 first = r_u32(0x800D2910);
        uint32 second = r_u32(0x800D2914);
        uint32 third = r_u32(0x800D2918);
        w_u32(0x800D3700, first);
        w_u32(0x800D3704, second);
        w_u32(0x800D3708, third);
        first = r_u32(0x800D291C);
        second = r_u32(0x800D2920);
        third = r_u32(0x800D2924);
        w_u32(0x800D370C, first);
        w_u32(0x800D3710, second);
        w_u32(0x800D3714, third);
        first = r_u32(0x800D2928);
        w_u32(0x800D3718, first);
        first = r_u32(0x800D2EE0);
        second = r_u32(0x800D2EE4);
        third = r_u32(0x800D2EE8);
        uint32 fourth = r_u32(0x800D2EEC);
        w_u32(0x800D2910, first);
        w_u32(0x800D2914, second);
        w_u32(0x800D2918, third);
        w_u32(0x800D291C, fourth);
        first = r_u32(0x800D2EF0);
        second = r_u32(0x800D2EF4);
        third = r_u32(0x800D2EF8);
        w_u32(0x800D2920, first);
        w_u32(0x800D2924, second);
        w_u32(0x800D2928, third);
        for (uint32 controller = 0; controller < 4; ++controller)
        {
            uint32 source = 0x800D29BC + controller * 144;
            uint32 destination = 0x800D3720 + controller * 128;
            for (uint32 block = 0; block < 8; ++block)
            {
                first = r_u32(source);
                second = r_u32(source + 4);
                third = r_u32(source + 8);
                fourth = r_u32(source + 12);
                w_u32(destination, first);
                w_u32(destination + 4, second);
                w_u32(destination + 8, third);
                w_u32(destination + 12, fourth);
                source += 16;
                destination += 16;
            }
            source = 0x800D2F8C + controller * 144;
            destination = 0x800D29BC + controller * 144;
            for (uint32 block = 0; block < 8; ++block)
            {
                first = r_u32(source);
                second = r_u32(source + 4);
                third = r_u32(source + 8);
                fourth = r_u32(source + 12);
                w_u32(destination, first);
                w_u32(destination + 4, second);
                w_u32(destination + 8, third);
                w_u32(destination + 12, fourth);
                source += 16;
                destination += 16;
            }
        }
    }
    uint32 leave_root = r_u16(0x800D1D08) & 0x800;
    if (!leave_root)
    {
        uint32 mode = r_u32(0x800D2F20);
        uint32 elapsed = r_u32(0x800D1D10);
        leave_root = mode == 2 ? elapsed >= 0x4B0 : elapsed >= 0x708;
    }
    if (leave_root)
    {
        uint32 menu = r_u32(0x80089BE4);
        if (menu == 0x8007FF14 && r_u32(0x800D2F20) != 2)
        {
            w_u32(0x800D1D10, 0);
            w_u32(0x800D2F20, 0);
            w_u32(0x80089BFC, 0);
            return 0;
        }
    }
    uint32 menu = r_u32(0x80089BE4);
    uint32 callback = r_u32(menu + 16);
    if (callback)
        draft_indirect(callback, 0u);
    menu = r_u32(0x80089BE4);
    sint32 selected = r_s8(menu + 21);
    uint32 selected_index = selected == -1 ? 0 : (uint32)selected;
    callback = r_u32(menu + 28 * selected_index + 36);
    if (callback)
        draft_indirect(callback, 0u);
    uint32 controller = r_u32(0x80089BEC);
    uint32 input = 0x800D1D00 + controller * 24;
    uint32 sound;
    if (r_u16(input + 10) & 0x40)
    {
        menu = r_u32(0x80089BE4);
        selected = r_s8(menu + 21);
        selected_index = selected == -1 ? 0 : (uint32)selected;
        uint32 target = r_u32(menu + 28 * selected_index + 28);
        if (!target)
            goto finish_navigation;
        uint32 changed = 0;
        if (target == 0x800D36E0 && menu != 0x8007FF9C)
        {
            changed = sub_800565A4(0x800D2910, 0x800D3700, 28) != 0;
            uint32 current = 0x800D29BC;
            uint32 backup = 0x800D3720;
            for (uint32 index = 0; index < 4; ++index)
            {
                if (sub_800565A4(current, backup, 128))
                    changed = 1;
                backup += 128;
                current += 144;
            }
        }
        if (changed && save_settings() != 1)
            goto finish_navigation;
        if (sub_800474AC())
        {
            menu = r_u32(0x80089BE4);
            target = r_u32(menu + 28 * selected_index + 28);
            if (target == 0x800D36E0 && menu != 0x8007FF9C)
            {
                w_u32(0x8007FFA8, menu);
                target = 0x8007FF9C;
                goto switch_menu;
            }
        }
        menu = r_u32(0x80089BE4);
        target = r_u32(menu + 28 * selected_index + 28);
    switch_menu:
        w_u32(0x80089BE4, target);
        sub_8003EDC0(0x800D1D00, 8);
        sub_8003EDC0(0x800D1D00, 8);
        sub_8003EDC0(0x800D1D00, 8);
        sound = 17;
        goto play_navigation_sound;
    }
    if ((r_u16(input + 8) & 0x10) && r_u32(0x80089BE8))
    {
        menu = r_u32(0x80089BE4);
        uint32 parent = r_u32(menu + 12);
        if (!parent)
            goto finish_navigation;
        w_u32(0x80089BE4, parent);
        sub_8003EDC0(0x800D1D00, 8);
        sub_8003EDC0(0x800D1D00, 8);
        sub_8003EDC0(0x800D1D00, 8);
        sound = 19;
        goto play_navigation_sound;
    }
    menu = r_u32(0x80089BE4);
    if (r_s8(menu + 21) == -1)
        goto finish_navigation;
    controller = r_u32(0x80089BEC);
    uint32 pressed = r_u16(0x800D1D08 + controller * 24);
    if (pressed & 0x1000)
    {
        for (;;)
        {
            menu = r_u32(0x80089BE4);
            selected = r_s8(menu + 21);
            uint32 raw_selected = r_u8(menu + 21);
            uint32 previous = selected ? raw_selected - 1 : r_u8(menu + 20) - 1;
            w_u8(menu + 21, previous);
            menu = r_u32(0x80089BE4);
            selected = r_s8(menu + 21);
            callback = r_u32(menu + 28 * (uint32)selected + 48);
            if (!callback || draft_indirect(callback, 0u))
                break;
        }
    }
    else
    {
        if (!(pressed & 0x4000))
            goto finish_navigation;
        do
        {
            menu = r_u32(0x80089BE4);
            uint32 count = r_u8(menu + 20);
            selected = r_s8(menu + 21);
            uint32 raw_selected = r_u8(menu + 21);
            w_u8(menu + 21, selected == (sint32)(count - 1) ? 0 : raw_selected + 1);
            menu = r_u32(0x80089BE4);
            selected = r_s8(menu + 21);
            callback = r_u32(menu + 28 * (uint32)selected + 48);
        } while (callback && !draft_indirect(callback, 0u));
    }
    sound = 18;
play_navigation_sound:
    sub_8004A294(22, sound, 0);
finish_navigation:
    menu = r_u32(0x80089BE4);
    if (menu == 0x800D36E0)
        w_u32(0x800D2F1C, 3);
    else
    {
        uint32 mode = r_u32(0x800D2F20);
        if (mode == 2)
            goto check_demo_timeout;
        if (menu == 0x8007FF14 && (r_u16(0x800D1D00) & 0xF) == 15)
        {
            w_u32(0x800D2F1C, 4);
            goto check_finish;
        }
        if (r_u32(0x800D2F20) != 2)
            goto check_finish;
    check_demo_timeout:
        menu = r_u32(0x80089BE4);
        if (menu == 0x8007FF14)
        {
            mode = r_u32(0x800D2F20);
            uint32 elapsed = r_u32(0x800D1D10);
            if (mode == 2 ? elapsed >= 0x4B0 : elapsed >= 0x708)
                w_u32(0x800D2F1C, 1);
        }
    }
check_finish:
    if (r_u32(0x800D2F1C))
    {
        w_u32(0x800D1D10, 0);
        w_u32(0x80089BE4, 0x8007FF14);
        w_u32(0x80089BEC, 0);
        w_u32(0x80089BF4, 0xFFFFFFFF);
        w_u32(0x800D2F20, 0);
        w_u32(0x80089BFC, 0);
        w_u32(0x80089C00, 1);
        return 1;
    }
    menu = r_u32(0x80089BE4);
    selected = r_s8(menu + 21);
    if (selected != -1 && r_u32(menu + 28 * (uint32)selected + 48))
    {
        for (;;)
        {
            selected = r_s8(menu + 21);
            callback = r_u32(menu + 28 * (uint32)selected + 48);
            if (draft_indirect(callback, 0u))
                break;
            menu = r_u32(0x80089BE4);
            uint32 count = r_u8(menu + 20);
            selected = r_s8(menu + 21);
            uint32 raw_selected = r_u8(menu + 21);
            w_u8(menu + 21, selected == (sint32)(count - 1) ? 0 : raw_selected + 1);
            menu = r_u32(0x80089BE4);
            selected = r_s8(menu + 21);
            if (!r_u32(menu + 28 * (uint32)selected + 48))
                break;
        }
    }
    if (r_u32(0x800D2F20) == 2)
    {
        if (r_u32(0x80089C00))
            w_u32(0x80089C0C, 0);
        menu = r_u32(0x80089BE4);
        if (sub_8004C6C0(menu))
        {
            if (!r_u32(0x80089C08))
            {
                w_u32(0x800D2EFC, 1);
                sub_80057750(0);
                sub_8003CD8C(0x8008ACC8);
                sub_8003D0A8(0x8008ACC8);
                sub_8003D0A8(0x800AE450);
                w_u32(0x80089C08, 1);
            }
            menu = r_u32(0x80089BE4);
            uint32 player;
            if (sub_8004C6C0(menu) == 1)
                player = r_u32(0x80089BEC);
            else
            {
                uint32 local = r_u32(0x800D28B8);
                uint32 remote = r_u32(0x800D28BC);
                uint32 opponent = r_u32(0x80089BF0);
                player = local + remote + opponent;
            }
            uint32 vehicle = r_u32(0x800D28D0 + player * 4);
            uint32 previous = r_u32(0x80089BF4);
            if (previous != vehicle)
            {
                uint32 image = r_u32(0x800D3D80 + vehicle * 4);
                sub_80048448(image);
                w_u32(0x80089BF4, vehicle);
            }
        }
        else
        {
            if (r_u32(0x80089C08))
            {
                w_u32(0x800D2EFC, 0);
                sub_80057750(0);
                sub_8003CD8C(0x8008ACC8);
                sub_8003D0A8(0x8008ACC8);
                sub_8003D0A8(0x800AE450);
                w_u32(0x80089C08, 0);
            }
            uint32 previous_menu = r_u32(0x80089C0C);
            menu = r_u32(0x80089BE4);
            if (previous_menu == menu)
                goto finish;
            w_u32(0x800D1E28, 0);
            sint32 angle = (sint32)sub_80039FD4() % 4096;
            uint32 radius = (uint32)((sint32)sub_80039FD4() % 5976 + 1024);
            sint32 height = (sint32)sub_80039FD4() % 1024 - 2048;
            uint32 position[3];
            uint32 sine = sub_8005AF24((uint32)angle);
            position[0] = (uint32)((sint32)(radius * sine + 2048) >> 12);
            uint32 cosine = sub_8005AFF4((uint32)angle);
            position[1] = (uint32)height;
            position[2] = (uint32)((sint32)(radius * cosine + 2048) >> 12);
            uint32 target[3] = {0, 0, 0};
            sub_8003EFA0(0x800D1DC0, position, target);
        }
        uint32 previous_menu = r_u32(0x80089C0C);
        menu = r_u32(0x80089BE4);
        if (previous_menu != menu)
            w_u32(0x80089C0C, menu);
    }
finish:
{
    uint32 entered = r_u32(0x80089C00);
    if (entered)
        w_u32(0x80089C00, 0);
    return entered;
}
}
