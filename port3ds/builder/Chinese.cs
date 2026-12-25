// The Chinese (iQue / 神游) edition (sm64ds_builder.py's chinese_*, made to give
// the same files to the bit; Languages.cs has the other editions). The game is
// the European ROM's code, so the Chinese edition is built from both dumps: the
// European one as for the European edition, and from the Chinese cartridge
// (ASMC) its message bank, the Chinese art under the European paths (the title/
// file-menu prompts, the player-select and game-over screens, the common icons,
// the 2D UI archives and the minigame's files), its title menu's pictures (the
// European banks keep their structure and the Chinese picture data goes into the
// matching slots, like the Korean edition), and chinese.bin / ctrl.bin, its
// arm9's font and text tables and its controller-mode label lists (the game's
// game/chinese.cpp and game/language.cpp read them).
//
// The Chinese font is the same 1bpp two-halves-per-code format as the Korean
// one (32 bytes a code, codes below 0x64 use one 8x16 glyph, 0x64 and up use
// two: a 16x16 character), but it has 1431 codes instead of 866, and the bank
// keeps the European message count (711), so no custom object-message-id table
// is needed: the European one serves.
using System;
using System.Collections.Generic;
using System.IO;
using System.Security.Cryptography;
using System.Text;

namespace Sm64dsEnhanced
{
    static class Chinese
    {
        public const string Title = "Super Mario 64 DS Enhanced (Chinese)";

        // The files taken out of the Chinese cartridge (sm64ds_builder.py's
        // CHINESE_FILES). The Chinese bank and the European-path textures below.
        static readonly string[] Files = {
            "data/DSMT/EUR/texBank_E.bmd",
            "data/message/msg_data_zh.bin",
        };
        // The Chinese cartridge's art under the European paths, dropped straight
        // in (CHINESE_TEXTURES): the title/file-menu prompts, the player-select
        // and game-over screens, the common icons, the 2D UI archives (their
        // member names are identical in both cartridges) and the minigame.
        static readonly string[] Textures = {
            "data/DSMT/EUR/title_demo_S_ncg.bin",
            "data/DSMT/EUR/file_menu_S_ncg.bin",
            "data/2D_cad/d_2d_upr_touch_to_select_nsc.bin",
            "data/2D_cad/d_2d_game_over_ncg.bin",
            "data/2D_cad/EUR/d_2d_scenario_player_select_S_ncg.bin",
            "data/2D_cad/EUR/d_2d_scenario_player_select_course_number_BG_S_ncg.bin",
            "data/2D_cad/EUR/d_2d_staff_roll_end_EUR_ncg.bin",
            "data/2D_cad/EUR/SPA/d_2d_cmn_icon_S_ncg.bin",
            "data/2D_cad/EUR/SPA/d_2d_staff_roll_cake_8bit_S_ncg.bin",
            "ARCHIVE/c2d.narc",
            "ARCHIVE/ces.narc",
            "MG/d_2d_mg_amida_face_S_ncg.bin", "MG/d_2d_mg_bg_card2_ncg.bin",
            "MG/d_2d_mg_bg_card2_nsc.bin", "MG/d_2d_mg_bg_luigi1_ncg.bin",
            "MG/d_2d_mg_bg_luigi1_nsc.bin", "MG/d_2d_mg_bg_option_nsc.bin",
            "MG/d_2d_mg_bg_pause_S_ncg.bin", "MG/d_2d_mg_bg_pause_nsc.bin",
            "MG/d_2d_mg_bg_slot_up_ncg.bin", "MG/d_2d_mg_bg_slot_up_nsc.bin",
            "MG/d_2d_mg_big_small_S_ncg.bin", "MG/d_2d_mg_card_S_ncg.bin",
            "MG/d_2d_mg_common_S_ncg.bin", "MG/d_2d_mg_jump_S_ncg.bin",
            "MG/d_2d_mg_menu_touch_S_ncg.bin", "MG/d_2d_mg_option_S_ncg.bin",
            "MG/d_2d_mg_pazzle_panel_S_ncg.bin", "MG/d_2d_mg_slot_S_ncg.bin",
            "MG/d_2d_mg_smart_ball_lay00_S_ncg.bin", "MG/d_2d_mg_smart_ball_lay01_S_ncg.bin",
            "MG/d_2d_mg_trampoline_S_ncg.bin", "MG/d_2d_msg_1pair_S_ncg.bin",
            "MG/d_2d_msg_2pair_S_ncg.bin", "MG/d_2d_msg_3card_S_ncg.bin",
            "MG/d_2d_msg_4card_S_ncg.bin", "MG/d_2d_msg_5card_S_ncg.bin",
            "MG/d_2d_msg_dislike_S_ncg.bin", "MG/d_2d_msg_draw_S_ncg.bin",
            "MG/d_2d_msg_esper_S_ncg.bin", "MG/d_2d_msg_full_house_S_ncg.bin",
            "MG/d_2d_msg_game_over_S_ncg.bin", "MG/d_2d_msg_goal_S_ncg.bin",
            "MG/d_2d_msg_hate_S_ncg.bin", "MG/d_2d_msg_hi_score_S_ncg.bin",
            "MG/d_2d_msg_level_S_ncg.bin", "MG/d_2d_msg_level_clear_S_ncg.bin",
            "MG/d_2d_msg_like_S_ncg.bin", "MG/d_2d_msg_love_S_ncg.bin",
            "MG/d_2d_msg_no_pair_S_ncg.bin", "MG/d_2d_msg_perfect_S_ncg.bin",
            "MG/d_2d_msg_quit_S_ncg.bin", "MG/d_2d_msg_result_hi_score_S_ncg.bin",
            "MG/d_2d_msg_retry_S_ncg.bin", "MG/d_2d_msg_start_S_ncg.bin",
            "MG/d_2d_msg_super_esper_S_ncg.bin", "MG/d_2d_msg_time_over_S_ncg.bin",
            "MG/d_2d_msg_too_bad_S_ncg.bin", "MG/d_2d_msg_where_S_ncg.bin",
            "MG/d_2d_msg_you_win_S_ncg.bin", "MG/d_2d_thum_3_slot_ncg.bin",
            "MG/d_2d_thum_jokyu_3_slot_ncg.bin", "MG/d_2d_thum_lui_sagase_ncg.bin",
            "MG/f_demo_back.bmd",
        };
        // every language's bank becomes the Chinese one
        const string Bank = "data/message/msg_data_zh.bin";
        static readonly string[] BankSlots = {
            "data/message/msg_data_eng.bin", "data/message/msg_data_frn.bin", "data/message/msg_data_gmn.bin",
            "data/message/msg_data_itl.bin", "data/message/msg_data_spn.bin",
        };
        const string TexBank = "data/DSMT/EUR/texBank_E.bmd";
        const string TexBankS = "data/DSMT/EUR/texBank_S.bmd";

        // chinese.bin's parts out of the Chinese arm9: address, size, sha256
        static readonly uint[] PartAddress = { 0x0208F360, 0x0209A640, 0x0209A740, 0x0209A464 };
        static readonly int[] PartSize = { 0xB2E0, 0x100, 0x100, 0x54 };
        static readonly string[] PartSha = {
            "c40befe5f6512f449e8b154b5e5929ec33b1b1ee68b56eedac122e3081bf5a36",   // the font (1431 codes)
            "474f87375556e7ebc18150a1436e3822faa8345f290fd3e3a1a0287676456a04",   // its widths
            "286254ebac58ce859a2736c8e271fef70dbba9ec64579951104fa6c7211b544c",   // the big font's widths
            "cb7ba96be5590d2451ea21fba7cdae2bfe6888a4539630be3083de9661f71bd2",   // the big font's codes
        };
        // digit glyph codes and button icons (provisional: the Korean values
        // where the Chinese font is known to differ; refine after hardware tests)
        static readonly ushort[] Digits = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
        static readonly byte[] Icons = { 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4 };

        // ctrl.bin's three controller-mode label lists in the Chinese overlay 1:
        // offset, length, sha256 (the language-5 slot Stage::PS_Render indexes).
        static readonly uint[] CtrlOff = { 0x1a04, 0x1934, 0x1b34 };
        static readonly int[] CtrlSize = { 304, 208, 344 };
        static readonly string[] CtrlSha = {
            "5b58e73791618a3642b0684ffebbb8e247754bf2a11deb325d2fdb7b137f864a",
            "c8f83cf10599844a534b4132daa6ec85f6d05c6095ee1036b1cdb239a44988dc",
            "8ba6611d824999f72f9da6875f21958fee346bcf6875fba78e059b177bb3d54d",
        };

        public class Data
        {
            public Dictionary<string, byte[]> Files;
            public byte[] Bin;    // chinese.bin
            public byte[] Ctrl;   // ctrl.bin
        }

        static void Fail(string text) { throw new BuildError(text); }
        static uint U32(byte[] b, long o) { return BitConverter.ToUInt32(b, (int)o); }
        static string Hex(byte[] h) { return Languages.Hex(h); }
        static byte[] Sha(byte[] b, int offset, int count) { return Languages.Sha(b, offset, count); }

        // A dump's game code, or "" if it can't be read.
        public static string Code(string path) { return Korean.Code(path); }

        // The Chinese dump's files, chinese.bin and ctrl.bin, checked against the cartridge.
        public static Data Extract(string path, Action<string> log)
        {
            byte[] arm9;
            var kb = Languages.SecondDump(path, "zh", out arm9);
            log("Super Mario 64 DS (ASMC, China), " + Math.Round(kb.Length / 1048576.0) + " MB");
            var want = new List<string>();
            want.AddRange(Files);
            want.AddRange(Textures);
            var files = Languages.NitroFiles(kb, want, "Chinese");
            foreach (var p in want)
                if (!files.ContainsKey(p)) Fail("The Chinese dump has no " + p + ". Re-dump the cartridge.");
            // chinese.bin: header + the arm9 parts + digits + icons + the title logo
            var body = new MemoryStream();
            for (int i = 0; i < PartAddress.Length; i++)
            {
                int o = (int)(PartAddress[i] - 0x02004000);
                if (o + PartSize[i] > arm9.Length || Hex(Sha(arm9, o, PartSize[i])) != PartSha[i])
                    throw Languages.NotThatCartridge("zh");
                body.Write(arm9, o, PartSize[i]);
            }
            foreach (var d in Digits) body.Write(BitConverter.GetBytes(d), 0, 2);
            body.Write(Icons, 0, Icons.Length);
            body.Write(new byte[1], 0, 1);   // icons[8], the eighth zero
            var logo = TitleLogo(kb);
            body.Write(logo, 0, logo.Length);
            var bin = new MemoryStream();
            var magic = Encoding.ASCII.GetBytes("SM64DS-CHINESE");
            bin.Write(magic, 0, magic.Length);
            bin.Write(new byte[2], 0, 2);
            bin.Write(BitConverter.GetBytes(1u), 0, 4);
            bin.Write(BitConverter.GetBytes((uint)(0x20 + body.Length)), 0, 4);
            bin.Write(new byte[8], 0, 8);
            body.WriteTo(bin);
            log("    the Chinese text: " + files.Count + " files and the font, checksums OK");
            return new Data { Files = files, Bin = bin.ToArray(), Ctrl = CtrlBin(kb) };
        }

        // The decompressed ARM9 overlay "id" of a dump (its overlay table at 0x50).
        static byte[] Overlay(byte[] dump, int id)
        {
            long fatOff = U32(dump, 0x48), ovtOff = U32(dump, 0x50), ovtSize = U32(dump, 0x54);
            for (long e = ovtOff; e < ovtOff + ovtSize; e += 32)
            {
                if (U32(dump, e) != id) continue;
                long fid = U32(dump, e + 24);
                long s = U32(dump, fatOff + fid * 8), en = U32(dump, fatOff + fid * 8 + 4);
                if (s > en || en > dump.Length) Fail("The Chinese dump's overlay " + id + " is damaged.");
                var raw = new byte[en - s];
                Array.Copy(dump, s, raw, 0, raw.Length);
                return ((U32(dump, e + 28) >> 24) & 1) != 0 ? Sm64dsEnhanced.Extract.ExpandBlz(raw) : raw;
            }
            Fail("The Chinese dump has no overlay " + id + ".");
            return null;
        }

        // build/assets/ctrl.bin: the edition's three controller-mode label lists.
        static byte[] CtrlBin(byte[] dump)
        {
            var ov = Overlay(dump, 1);
            var body = new MemoryStream();
            for (int i = 0; i < 3; i++)
            {
                int o = (int)CtrlOff[i];
                if (o + CtrlSize[i] > ov.Length || Hex(Sha(ov, o, CtrlSize[i])) != CtrlSha[i])
                    throw Languages.NotThatCartridge("zh");
                body.Write(BitConverter.GetBytes((uint)CtrlSize[i]), 0, 4);
                body.Write(ov, o, CtrlSize[i]);
            }
            var b = body.ToArray();
            var bin = new MemoryStream();
            var magic = Encoding.ASCII.GetBytes("SM64DS-CTRL");
            bin.Write(magic, 0, magic.Length);
            bin.Write(new byte[5], 0, 5);
            bin.Write(BitConverter.GetBytes(1u), 0, 4);
            bin.Write(BitConverter.GetBytes((uint)(0x20 + b.Length)), 0, 4);
            bin.Write(new byte[8], 0, 8);
            bin.Write(b, 0, b.Length);
            return bin.ToArray();
        }

        // The title screen logo out of overlay 7: its 556-byte palette (the sixth
        // PALT block) and its character tiles (the CHAR of the logo's size, padded
        // or trimmed to the 33392 the port's overlay data occupies).
        static byte[] TitleLogo(byte[] dump)
        {
            var ov = Overlay(dump, 7);
            var pals = new List<byte[]>();
            for (int i = IndexOf(ov, "PALT", 0); i >= 0; i = IndexOf(ov, "PALT", i + 1))
            {
                int st = i - 16;
                if (U32(ov, st + 8) == 556)
                {
                    var p = new byte[556];
                    Array.Copy(ov, st, p, 0, 556);
                    pals.Add(p);
                }
            }
            byte[] chr = null;
            for (int i = IndexOf(ov, "CHAR", 0); i >= 0; i = IndexOf(ov, "CHAR", i + 1))
            {
                int st = i - 16;
                uint sz = U32(ov, st + 8);
                if (sz == 33388 || sz == 33392 || sz == 33404)
                {
                    chr = new byte[33392];
                    int n = (int)Math.Min(sz, 33392);
                    Array.Copy(ov, st, chr, 0, n);
                    break;
                }
            }
            if (pals.Count < 6 || chr == null) Fail("The Chinese dump has no title logo blocks in overlay 7.");
            var outp = new byte[556 + 33392];
            Array.Copy(pals[5], 0, outp, 0, 556);
            Array.Copy(chr, 0, outp, 556, 33392);
            return outp;
        }

        static int IndexOf(byte[] b, string s, int from)
        {
            var t = Encoding.ASCII.GetBytes(s);
            for (int i = from; i + t.Length <= b.Length; i++)
            {
                bool ok = true;
                for (int j = 0; j < t.Length; j++) if (b[i + j] != t[j]) { ok = false; break; }
                if (ok) return i;
            }
            return -1;
        }

        // The data offset of the BMD texture (table 0x18) or palette (0x20) called
        // name; -1 when there is none (the Chinese bank numbers its pictures
        // differently, so a miss is normal here and the slot is simply skipped).
        static int BmdFind(byte[] dec, int tableOff, int countOff, int stride, string name, out int size)
        {
            size = 0;
            int cnt = (int)U32(dec, countOff);
            long tbl = U32(dec, tableOff);
            if (tbl == 0 || cnt == 0 || cnt > 200 || tbl >= dec.Length) return -1;
            var want = Encoding.ASCII.GetBytes(name);
            for (int i = 0; i < cnt; i++)
            {
                long e = tbl + i * stride;
                if (e + stride > dec.Length) break;
                long no = U32(dec, e);
                if (no >= dec.Length) continue;
                int end = Array.IndexOf(dec, (byte)0, (int)no);
                bool same = end - no == want.Length;
                for (int j = 0; same && j < want.Length; j++) if (dec[no + j] != want[j]) same = false;
                if (!same) continue;
                size = (int)U32(dec, e + 8);
                return (int)U32(dec, e + 4);
            }
            return -1;
        }

        static void TexCopy(byte[] e, byte[] z, string en, string zn)
        {
            int es, zs, eo = BmdFind(e, 0x18, 0x14, 20, en, out es), zo = BmdFind(z, 0x18, 0x14, 20, zn, out zs);
            if (eo >= 0 && zo >= 0 && es == zs) Array.Copy(z, zo, e, eo, es);
        }
        static void PalCopy(byte[] e, byte[] z, string en, string zn)
        {
            int es, zs, eo = BmdFind(e, 0x20, 0x1C, 16, en, out es), zo = BmdFind(z, 0x20, 0x1C, 16, zn, out zs);
            if (eo >= 0 && zo >= 0) Array.Copy(z, zo, e, eo, Math.Min(es, zs));
        }

        // The Chinese title picture paints the mini-game button over the corner
        // the menu samples for the wrench, and the wrench over the corner the menu
        // samples for the mini-game. The picture is 128x128 at 8bpp: move the
        // mini-game button (64x40 at (64,0)) into the wrench's slot (0,80), the
        // wrench (32x32 at (0,80)) into the mini-game's slot (96,0), and blank the rest.
        static void Unswap(byte[] buf, string name)
        {
            int size, off = BmdFind(buf, 0x18, 0x14, 20, name, out size);
            if (off < 0 || size != 0x4000) return;
            var tex = new byte[size];
            Array.Copy(buf, off, tex, 0, size);
            var mini = new byte[40 * 64];
            for (int y = 0; y < 40; y++) Array.Copy(tex, y * 128 + 64, mini, y * 64, 64);
            var wrench = new byte[32 * 32];
            for (int y = 0; y < 32; y++) Array.Copy(tex, (80 + y) * 128, wrench, y * 32, 32);
            for (int y = 0; y < 40; y++) Array.Copy(mini, y * 64, tex, (80 + y) * 128, 64);
            for (int y = 0; y < 40; y++) Array.Clear(tex, y * 128 + 64, 64);
            for (int y = 0; y < 32; y++) Array.Copy(wrench, y * 32, tex, y * 128 + 96, 32);
            for (int y = 80; y < 112; y++) Array.Clear(tex, y * 128 + 64, 32);
            Array.Copy(tex, 0, buf, off, size);
        }

        // The title menu's two texture banks for the Chinese edition (sm64ds_builder.py's
        // chinese_texbanks says how): the European banks, which the game's menu is made
        // for, with the Chinese cartridge's picture data in the matching slots. The
        // Chinese bank numbers its pictures differently (title_menu_U where the European
        // has title_menu_E, and no title_opt_ok), so its file cannot replace the European
        // one -- the loader looks the European names up and crashes on a miss.
        static void Texbanks(byte[] euE, byte[] euS, byte[] zhE, out byte[] outE, out byte[] outS)
        {
            byte[] e = Face.Lz77(euE), s = Face.Lz77(euS), z = Face.Lz77(zhE);
            // texBank_E: the textures (same sizes)
            TexCopy(e, z, "file_menu_U", "file_menu_U");
            TexCopy(e, z, "wallpaper_logo_U", "wallpaper_logo_U");
            TexCopy(e, z, "title_menu_E", "title_menu_U");
            TexCopy(e, z, "title_option_EU", "title_option_U");
            Unswap(e, "title_menu_E");
            // texBank_E: the palettes (the Chinese cartridges use fewer colours, so
            // copy the shorter one's prefix)
            PalCopy(e, z, "file_menu_U_pl", "file_menu_U_pl");
            PalCopy(e, z, "title_menu_E_pl", "title_menu_U_pl");
            PalCopy(e, z, "title_option_pl", "title_option_U_pl");
            PalCopy(e, z, "wallpaper_logo_U", "wallpaper_logo_U_pl");
            // the OK button: the game runs in the Spanish slot and draws title_opt_ok's
            // LISTO; the Chinese cartridge bakes its 确定! into title_option_U's bottom-right
            // 64x32, so copy that into both buttons of title_opt_ok, and its palette.
            int zs, es, zo = BmdFind(z, 0x18, 0x14, 20, "title_option_U", out zs);
            int eo = BmdFind(e, 0x18, 0x14, 20, "title_opt_ok", out es);
            if (zo >= 0 && eo >= 0 && es == 0x2000)
            {
                var ok = new byte[0x2000];
                for (int y = 0; y < 32; y++)
                {
                    Array.Copy(z, zo + (32 + y) * 256 + 192, ok, y * 256 + 8, 64);
                    Array.Copy(z, zo + (32 + y) * 256 + 192, ok, y * 256 + 96, 64);
                }
                Array.Copy(ok, 0, e, eo, 0x2000);
            }
            PalCopy(e, z, "title_opt_ok", "title_option_U_pl");
            // texBank_S: the Chinese title and file menu pictures (the game runs in the
            // Spanish slot and its menus come from there), plus their palettes.
            TexCopy(s, z, "title_menu_S", "title_menu_U");
            TexCopy(s, z, "file_menu_S", "file_menu_U");
            Unswap(s, "title_menu_S");
            PalCopy(s, z, "title_menu_S_pl", "title_menu_U_pl");
            PalCopy(s, z, "file_menu_S_pl", "file_menu_U_pl");
            outE = Languages.Lz77Wrap(e);
            outS = Languages.Lz77Wrap(s);
        }

        // The Chinese files over the European ones in work (Extract.Run's folder).
        public static void Apply(string work, Data zh, Action<string> log)
        {
            var neu = new Dictionary<string, byte[]>();
            foreach (var p in Textures) neu[p] = zh.Files[p];
            foreach (var p in BankSlots) neu[p] = zh.Files[Bank];
            byte[] e, s;
            Texbanks(Languages.ReadFile(work, TexBank), Languages.ReadFile(work, TexBankS), zh.Files[TexBank],
                     out e, out s);
            neu[TexBank] = e;
            neu[TexBankS] = s;

            int changed = Languages.ReplaceFiles(work, neu, "Chinese");
            string assets = Path.Combine(work, "build", "assets");
            File.WriteAllBytes(Path.Combine(assets, "chinese.bin"), zh.Bin);
            File.WriteAllBytes(Path.Combine(assets, "ctrl.bin"), zh.Ctrl);
            File.WriteAllBytes(Path.Combine(assets, "langpack.bin"), Languages.Langpack("zh", null));
            log("    " + neu.Count + " files Chinese, " + changed + " entries in the file table updated");
        }
    }
}