/* Synthetic CJK names and language selection. See README for the test command. */
#include "sv_module.c"

static u16 screen[2048] = {0, u'皮', u'卡', u'丘', 0, u'伊', u'布', 0, 'L', 'v', '.', '5', '0', 0};
static const u8* page_data(void* ctx, uint64_t addr, size_t size) {
    return (const u8*)screen;
}

int main(void) {
    EdenDsmodHostApi h = {0};
    h.get_read_pointer = page_data;
    g_lang_seen = 1;
    g_lang_last = 9;
    if (auto_ui() != 0 || strcmp_(status_short(0x10), "灼伤")) return 1;
    g_lang_last = 10;
    g_ui = auto_ui();
    if (g_ui != 3 || strcmp_(status_short(0x10), "灼傷")) return 2;
    u16 list[40];
    if (sp_list(25, list, 40) != 25 || list[24] != 1025) return 3;
    memcpy(nb_species, "\0皮卡丘\0伊布", 18);
    no_species[1] = 1;
    no_species[2] = 11;
    g_species.count = 3;
    S.lo = NS.cur = 4096;
    S.hi = 8192;
    ns_step(&h, 4096);
    if (NS.hits != 3 || ns_place(4098)->what != 1 || ns_place(4106)->what != 2 ||
        ns_place(4112)->what != 2050) return 4;
    if (pos_ok(0, 0) || !pos_ok(2444, -730)) return 5;
    /* Missing species and an extra form must not shift the base entry. */
    u8 tbl[72] = {'A','H','T','B',2};
    tbl[16] = tbl[48] = 22;
    memcpy(tbl + 18, "ZKN_COMMENT_A_909_000", 22);
    memcpy(tbl + 50, "ZKN_COMMENT_A_909_001", 22);
    g_zukan.count = 2;
    no_zukan[0] = 1;
    no_zukan[1] = 3;
    memcpy(nb_zukan, "\0A\0B", 5);
    index_comments(tbl, sizeof(tbl), &g_zukan);
    if (no_zukan[909] != 1 || no_zukan[908]) return 6;
    return 0;
}
