# 03 — Backup Schermata ABOUT su Device (HOME -> SETTINGS -> ABOUT)

```c
1362-            draw_column(c, d->label, mod_dst_name(TSEL, *vp), "", *vp ? VAL(c) : T_DIM, -1, mod_dst_icon(TSEL, *vp));
1363-            continue;
1364-        }
1365-        if (vp == &TSEL->p[P_LRATE] && TSEL->p[P_LSYNC]) {   /* LFO 2 SYNC on: RATE does nothing, DIM (1.2) */
1366-            draw_column(c, d->label, val, unit, T_DIM, RATIO(d, *vp), param_icon(d, *vp));
1367-            continue;
1368-        }
1369-        draw_column(c, d->label, val, unit, VAL(c), d->fmt == F_ENUM && d->max < 2 ? -1 : RATIO(d, enum_rank(d, *vp)),
1370-                    param_icon(d, *vp));
1371-    }
1372-}
1373-
1374-
1375-/* The power-on splash (main.c fm1_main, web/emu felucca_web.c; 1.1.5): a RAISE square centred on the screen, square
1376- * corners (in every style; LINE too: RAISE from the palette's SURF), in it in AF_M, the ink SPL_PAD in from the left:
1377- * at the top the name and the version, the first line's capitals' top SPL_PAD down; at the bottom the maker and
1378- * "with community", the last line's capitals' bottom (its baseline) SPL_PAD up from the square's bottom. Both
1379- * margins are measured to the capitals (the descender of "community" hangs into the bottom one, as off a baseline).
1380- * The square (176 x 176) is more than the canvas (CV_MAX, 240 x 124): it is filled straight on the screen and its
1381- * two text bands drawn on it as canvases, the top one from the square's top edge, the bottom one to its bottom edge.
1382- * In the saved palette (settings_init before it) */
1383-#define SPL_SQ 176                                  /* the square (even: centred exactly) */
1384-#define SPL_X0 ((240u - SPL_SQ) / 2u)               /* its top-left on the screen (x and y) */
1385-#define SPL_PAD 16                                  /* the text's inset: left (its ink), top and bottom (the capitals) */
1386-#define SPL_PITCH 20                                /* line to line */
1387:static const char *const SPLASH_LINES[] = {"DR0GO-OS v2.9.5", "WRONG IS RIGHT", "14 ENG + 406 PRST", "64-SEQ + RADIO"};
1388-static const uint32_t CIGNALE_BODY[15] = {
1389-    0x00155400u, 0x003FFE00u, 0x00FFFF80u, 0x01FFFFC0u, 0x03FFFFF0u,
1390-    0x07FFFFF8u, 0x0FFFFFFCu, 0x1FFFFFFCu, 0x1FFFFFF8u, 0x0FFFFFE0u,
1391-    0x07F83F80u, 0x03C00F00u, 0x03800E00u, 0x03000C00u, 0x07001C00u
1392-};
1393-static const uint32_t CIGNALE_TUSK[15] = {
1394-    0, 0, 0, 0x10u, 0x08u, 0x03u, 0x06u, 0x0Cu, 0, 0, 0, 0, 0, 0, 0
1395-};
1396-static void draw_cignale_splash(void) {
1397-    lcd_fill(SPL_X0 + 2, 94, SPL_SQ - 4, 52, 0x0000u);
1398-    lcd_fill(SPL_X0 + 2, 94, SPL_SQ - 4, 2, 0xFFFFu);
1399-    lcd_fill(SPL_X0 + 2, 144, SPL_SQ - 4, 2, 0xFFFFu);
1400-    draw_text_box(SPL_X0, 102, SPL_SQ, &AF_M, "WRONG IS RIGHT", 0xFFFFu, 1);
1401-    draw_text_box(SPL_X0, 122, SPL_SQ, &AF_S, "IL GENIO E IL MAGGIORDOMO", T_THEME, 1);
1402-}
1403-/* a band of two lines, h tall, at y on the screen: the first line's top at ly; the two lines' capitals declared
1404- * against al0..al1 (mode: AL_V the band centred there, AL_B the last baseline on al1) */
1405-static void splash_band(uint32_t y, uint32_t h, int32_t ly, const char *const *l, uint32_t mode, int32_t al0,
1406-                        int32_t al1, const char *tag)
1407-{
1408-    cv_begin(SPL_SQ, h, T_RAISE);
1409-    GFX_HOOK_ALIGN(0, al0, 0, al1, mode | AL_N(2), tag);
1410-    cv_text_on(SPL_PAD, ly, &AF_M, l[0], T_TEXT, T_RAISE);
1411-    cv_text_on(SPL_PAD, ly + SPL_PITCH, &AF_M, l[1], T_TEXT, T_RAISE);
1412-    cv_blit(SPL_X0, y);
--
1640-    cv_key_hint(10 + HALF_UP(90 - kh_ink(KC_OCTDN, "NO")), 80 + HALF_UP(26 - KC_H), KC_OCTDN, "NO", 1, T_RAISE);   /* (ink centred) */
1641-    cv_rrect(108, 80, 90, 26, 6, T_THEME, T_SURF);    /* OCT+: YES (on the THEME fill: an INK keycap, THEME label) */
1642-    {
1643-        int32_t x = 108 + HALF_UP(90 - kh_ink(KC_OCTUP, "YES"));
1644-        GFX_HOOK_ALIGN(108, 80, 198, 106, AL_HV | AL_N(2), "dialog button YES");
1645-        x = cv_keycap(x, 80 + HALF_UP(26 - KC_H), KC_OCTUP, T_INK, T_THEME, T_THEME);
1646-        cv_text_on(x + KH_GAP, 80 + HALF_UP(26 - KC_H) - 1, &AF_S, "YES", T_INK, T_THEME);
1647-    }
1648-    cv_blit(DLG_X, DLG_Y);
1649-}
1650-
1651-/* the stored STYLE (ui_style: the menu, a settings import, a restore) into gfx.c's copy: the tokens again, all redrawn */
1652-static void style_apply(void)
```
