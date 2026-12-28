// obd_p0704_clutch_plaus @ 0db7a6  (160 bytes)

/* task 0x2F (1 s): P0704 (id 0x0A): FD82.6 latched when running at speed >= cal 0x449 (57 km/h); at
   the next standstill (FD76.10 clear) counter 0xCC0E += 1 (limit 16) unless a clutch release edge
   FD82.5 was seen (then 0 = passed); >= 16 -> failed; FD9E.10; not manual -> DTC cleared */

void obd_p0704_clutch_plaus(void)

{
  byte bVar1;
  byte bVar2;
  
  if ((v_trans_mode == '\0') &&
     ((((DAT_00fd74 & 0x40) != 0 && ((DAT_00fd74 & 0x100) != 0)) || (c_clutch_or_softdetect != '\0')
      ))) {
    if ((v_pwr_flags & 0x4000) != 0) {
      if (((v_eng_flags & 1) == 0) && (c_p0704_min_speed <= v_vehicle_speed)) {
        DAT_00fd82 = DAT_00fd82 | 0x40;
      }
      if (((DAT_00fd76 & 0x400) == 0) && ((DAT_00fd82 & 0x40) != 0)) {
        bVar1 = *(byte *)((uint3)(USHORT_090ee0 + 3 & 0x3fff) + 0x70000);
        if ((DAT_00fd82 & 0x20) == 0) {
          if ((v_p0704_cnt < bVar1) &&
             (bVar2 = lib_add_sat_u8(v_p0704_cnt,
                                     *(undefined1 *)((uint3)(USHORT_090ee0 + 2 & 0x3fff) + 0x70000))
             , v_p0704_cnt = bVar1, bVar2 <= bVar1)) {
            v_p0704_cnt = bVar2;
          }
        }
        else {
          v_p0704_cnt = 0;
        }
        DAT_00fd82 = DAT_00fd82 & 0xff9f;
        if (v_p0704_cnt < bVar1) {
          if (v_p0704_cnt != 0) {
            return;
          }
          obd_fault_report(10,0);
        }
        else {
          obd_fault_report(10,1);
        }
        v_flt_present_bits = v_flt_present_bits & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
      }
    }
  }
  else {
    obd_dtc_clear(10);
  }
  return;
}


/* ---- disassembly ----
0db7a6  mov [-r0],r6
0db7a8  movb RL1,0xcbba
0db7ac  jmpa cc_NE,0x0db83c
0db7b0  jnb 0xfd74.0x6,0x0db7b8
0db7b4  jb 0xfd74.0x8,0x0db7c0
0db7b8  LAB_0db7b8: movb RL6,0x47f
0db7bc  jmpa cc_EQ,0x0db83c
0db7c0  LAB_0db7c0: jnb 0xfd8a.0xe,0x0db842
0db7c4  jb 0xfdbe.0x0,0x0db7d4
0db7c8  movb RL6,0xcbc6
0db7cc  cmpb RL6,0x449
0db7d0  jmpr cc_C,0x0db7d4
0db7d2  bset 0xfd82.0x6
0db7d4  LAB_0db7d4: jb 0xfd76.0xa,0x0db842
0db7d8  jnb 0xfd82.0x6,0x0db842
0db7dc  mov r12,0x8ee0
0db7e0  movb RL6,[r12+#0x3]
0db7e4  jnb 0xfd82.0x5,0x0db7ee
0db7e8  movb 0xcc0e,0xff1c
0db7ec  jmpr cc_UC,0x0db814
0db7ee  LAB_0db7ee: cmpb RL6,0xcc0e
0db7f2  jmpr cc_ULE,0x0db814
0db7f4  movbz r12,0xcc0e
0db7f8  mov r13,0x8ee0
0db7fc  movb RL1,[r13+#0x2]
0db800  movbz r13,RL1
0db802  calls 0x0a42ce
0db806  movb 0xcc0e,RL4
0db80a  cmpb RL6,0xcc0e
0db80e  jmpr cc_NC,0x0db814
0db810  movb 0xcc0e,RL6
0db814  LAB_0db814: bclr 0xfd82.0x6
0db816  bclr 0xfd82.0x5
0db818  cmpb RL6,0xcc0e
0db81c  jmpr cc_UGT,0x0db828
0db81e  mov r12,#0xa
0db820  mov r13,#0x1
0db822  calls 0x0b6f98
0db826  jmpr cc_UC,0x0db836
0db828  LAB_0db828: movb RL6,0xcc0e
0db82c  jmpr cc_NE,0x0db842
0db82e  mov r12,#0xa
0db830  mov r13,#0x0
0db832  calls 0x0b6f98
0db836  LAB_0db836: bmov 0xfd9e.0xa,0xfd9c.0x1
0db83a  jmpr cc_UC,0x0db842
0db83c  LAB_0db83c: mov r12,#0xa
0db83e  calls 0x0b75cc
0db842  LAB_0db842: mov r6,[r0+]
0db844  rets
*/
