// obd_clutch_edge_task @ 0db782  (36 bytes)

/* task 0x30 (10 ms): manual with clutch switch (FD74.6&.8 or cal 0x47F): FD82.5 = clutch release
   edge seen (FD40.7 1->0), FD82.4 = previous FD40.7 */

void obd_clutch_edge_task(void)

{
  if ((v_trans_mode == '\0') &&
     ((((DAT_00fd74 & 0x40) != 0 && ((DAT_00fd74 & 0x100) != 0)) || (c_clutch_or_softdetect != '\0')
      ))) {
    if (((DAT_00fd82 & 0x10) != 0) && ((v_drv_flags & 0x80) == 0)) {
      DAT_00fd82 = DAT_00fd82 | 0x20;
    }
    DAT_00fd82 = DAT_00fd82 & 0xffef | ((v_drv_flags & 0x80) >> 7) << 4;
  }
  return;
}


/* ---- disassembly ----
0db782  movb RL1,0xcbba
0db786  jmpr cc_NE,0x0db7a4
0db788  jnb 0xfd74.0x6,0x0db790
0db78c  jb 0xfd74.0x8,0x0db796
0db790  LAB_0db790: movb RL1,0x47f
0db794  jmpr cc_EQ,0x0db7a4
0db796  LAB_0db796: jnb 0xfd82.0x4,0x0db7a0
0db79a  jb 0xfd40.0x7,0x0db7a0
0db79e  bset 0xfd82.0x5
0db7a0  LAB_0db7a0: bmov 0xfd82.0x4,0xfd40.0x7
0db7a4  LAB_0db7a4: rets
*/
