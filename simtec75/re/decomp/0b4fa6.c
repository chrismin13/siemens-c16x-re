// io_gen_lamp_check @ 0b4fa6  (124 bytes)

/* task 0x6F: P0621 (id 0x18) generator L-terminal (P8.3/0xFD40.11) plausibility vs rpm/32 >=
   0x7024A (17 = 544 rpm) */

void io_gen_lamp_check(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  
  if ((v_pwr_flags & 0x800) == 0) {
    DAT_00c7f1 = c_gen_lamp_hi_cnt;
  }
  else if (v_rpm32 < c_gen_lamp_rpm_thr) {
    bVar3 = 1;
    if (DAT_00c7f0 != '\0') {
      DAT_00c7f0 = DAT_00c7f0 + -1;
      if ((v_drv_flags & 0x800) == 0) {
LAB_0b4ff2:
        uVar1 = 0;
      }
      else {
        uVar1 = 1;
      }
      goto LAB_0b4ff4;
    }
  }
  else {
    DAT_00c7f0 = '\0';
    cVar2 = obd_fault_get_symptom(0x18);
    if (((cVar2 != '\x01') && ((v_eng_flags & 1) == 0)) && ((v_eng_flags & 2) == 0)) {
      bVar3 = 10;
      if (DAT_00c7f1 != '\0') {
        DAT_00c7f1 = DAT_00c7f1 + -1;
        bVar3 = 10;
        goto LAB_0b5018;
      }
      if ((v_drv_flags & 0x800) != 0) goto LAB_0b4ff2;
      uVar1 = 2;
LAB_0b4ff4:
      obd_fault_report_deb(0x18,uVar1);
      DAT_00fda0 = DAT_00fda0 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
      goto LAB_0b5018;
    }
  }
  bVar3 = 1;
LAB_0b5018:
  DAT_00f61e = (ushort)bVar3;
  return;
}


/* ---- disassembly ----
0b4fa6  mov [-r0],r6
0b4fa8  jnb 0xfd8a.0xb,0x0b500e
0b4fac  movb RL1,0xcada
0b4fb0  cmpb RL1,0x24a
0b4fb4  jmpr cc_NC,0x0b4fca
0b4fb6  movb RL6,#0x1
0b4fb8  movb RL2,0xc7f0
0b4fbc  jmpr cc_EQ,0x0b5016
0b4fbe  addb 0xc7f0,0xff1e
0b4fc2  jnb 0xfd40.0xb,0x0b4ff2
0b4fc6  movb RL1,#0x1
0b4fc8  jmpr cc_UC,0x0b4ff4
0b4fca  LAB_0b4fca: movb 0xc7f0,0xff1c
0b4fce  mov r12,#0x18
0b4fd2  calls 0x0b7460
0b4fd6  cmpb RL4,#0x1
0b4fd8  jmpr cc_EQ,0x0b5016
0b4fda  jb 0xfdbe.0x0,0x0b5016
0b4fde  jb 0xfdbe.0x1,0x0b5016
0b4fe2  movb RL6,#0xa
0b4fe4  movb RL1,0xc7f1
0b4fe8  jmpr cc_NE,0x0b5008
0b4fea  jb 0xfd40.0xb,0x0b4ff2
0b4fee  movb RL1,#0x2
0b4ff0  jmpr cc_UC,0x0b4ff4
0b4ff2  LAB_0b4ff2: movb RL1,#0x0
0b4ff4  LAB_0b4ff4: mov [-r0],r1
0b4ff6  mov r12,#0x18
0b4ffa  mov r1,[r0+]
0b4ffc  movbz r13,RL1
0b4ffe  calls 0x0b6b68
0b5002  bmov 0xfda0.0x8,0xfd9c.0x1
0b5006  jmpr cc_UC,0x0b5018
0b5008  LAB_0b5008: addb 0xc7f1,0xff1e
0b500c  jmpr cc_UC,0x0b5018
0b500e  LAB_0b500e: movb RL6,0x2ef
0b5012  movb 0xc7f1,RL6
0b5016  LAB_0b5016: movb RL6,#0x1
0b5018  LAB_0b5018: movbz r6,RL6
0b501a  mov 0xf61e,r6
0b501e  mov r6,[r0+]
0b5020  rets
*/
