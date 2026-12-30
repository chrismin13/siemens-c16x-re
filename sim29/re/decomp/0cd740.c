// drv_gear_mon_fault_upd @ 0cd740  (52 bytes)

/* Called by drv_vss_gear_calc (0dbfc6): updates load/RPM/pedal monitor fault summary 0xFD5A.14 when
   0xFDAA.12 set */

void drv_gear_mon_fault_upd(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_mon_flags_fd52;
    if (((((uVar1 & 0x10) == 0) && (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0)) &&
        (uVar1 = v_mon_flags_fd18, (uVar1 & 0x4000) == 0)) &&
       (((uVar1 = v_mon_flags_fd5c, (uVar1 & 0x10) == 0 &&
         (uVar1 = v_mon_flags_fd52, (uVar1 & 4) == 0)) &&
        (uVar1 = v_vid_o2_flags, (uVar1 & 0x80) == 0)))) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar2 = v_mon_state_flags;
    uVar3 = PSW;
    uVar1 = v_mon_state_flags;
    v_mon_state_flags = uVar1 & 0xbfff | ((uVar3 & 0x40) >> 6) << 0xe;
  }
  return;
}


/* ---- disassembly ----
0cd740  jnb 0xfdaa.0xc,0x0cd772
0cd744  jb 0xfd52.0x4,0x0cd768
0cd748  jmpr cc_UC,0x0cd74a
0cd74a  LAB_0cd74a: jb 0xfd2c.0x6,0x0cd768
0cd74e  jmpr cc_UC,0x0cd750
0cd750  LAB_0cd750: jb 0xfd18.0xe,0x0cd768
0cd754  jmpr cc_UC,0x0cd756
0cd756  LAB_0cd756: jb 0xfd5c.0x4,0x0cd768
0cd75a  jmpr cc_UC,0x0cd75c
0cd75c  LAB_0cd75c: jb 0xfd52.0x2,0x0cd768
0cd760  jmpr cc_UC,0x0cd762
0cd762  LAB_0cd762: jb 0xfd88.0x7,0x0cd768
0cd766  jmpr cc_UC,0x0cd76c
0cd768  LAB_0cd768: bset 0xff10.0x6
0cd76a  jmpr cc_UC,0x0cd76e
0cd76c  LAB_0cd76c: bclr 0xff10.0x6
0cd76e  LAB_0cd76e: bmov 0xfd5a.0xe,0xff10.0x6
0cd772  LAB_0cd772: rets
*/
