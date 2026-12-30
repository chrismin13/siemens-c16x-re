// crk_isr_t5_stall @ 0eb29e  (122 bytes)

/* vec 0x25 T5IC (bank 0xFB88): GPT2 T5 (fcpu/4, 0.167 us, 10.923 ms/ovf) ovf counter 0xF992++ &
   stall watchdog (>5 ovfs=65.5 ms synced, >183=2.00 s unsynced) */

void crk_isr_t5_stall(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  sVar1 = v_crk_t5_ovf;
  v_crk_t5_ovf = sVar1 + 1;
  uVar5 = v_crk_sync_flags;
  if ((uVar5 & 8) == 0) {
    sVar1 = T7;
    sVar2 = DAT_00f98e;
    if (sVar1 == sVar2) {
      sVar1 = DAT_00f990;
      DAT_00f990 = sVar1 + 1;
      uVar5 = v_crk_sync_flags;
      if ((uVar5 & 0x200) == 0) {
        uVar5 = 0xb7;
      }
      else {
        uVar5 = v_cam_crk_flags;
        if ((uVar5 & 0x200) == 0) {
          uVar5 = 5;
        }
        else {
          uVar5 = 0xb7;
        }
      }
      uVar3 = DAT_00f990;
      if (uVar5 < uVar3) {
        uVar5 = S0EIC;
        S0EIC = uVar5 & 0xffbf;
        uVar5 = T6IC;
        T6IC = uVar5 & 0xffbf;
        uVar5 = S0TIC;
        S0TIC = uVar5 & 0xffbf;
        uVar5 = CC6IC;
        CC6IC = uVar5 & 0xffbf;
        uVar5 = CC15IC;
        CC15IC = uVar5 & 0xffbf;
        uVar5 = T5IC;
        T5IC = uVar5 & 0xffbf;
        uVar5 = T4IC;
        T4IC = uVar5 & 0xffbf;
        uVar5 = T4CON;
        T4CON = uVar5 & 0xffbf;
        uVar5 = T01CON;
        T01CON = uVar5 & 0xffbf;
        uVar5 = T78CON;
        T78CON = uVar5 & 0xffbf;
        uVar5 = v_crk_sync_flags;
        v_crk_sync_flags = uVar5 | 0x80;
        uVar5 = v_crk_sync_flags;
        v_crk_sync_flags = uVar5 | 0x40;
        sVar1 = DAT_00f99a;
        DAT_00f99a = sVar1 + 1;
      }
    }
    else {
      uVar4 = T0;
      DAT_00f98e = uVar4;
      DAT_00f990 = 0;
    }
  }
  else {
    uVar5 = v_crk_sync_flags;
    v_crk_sync_flags = uVar5 & 0xfff7;
    uVar4 = T0;
    DAT_00f98e = uVar4;
    DAT_00f990 = 0;
  }
  return;
}


/* ---- disassembly ----
0eb29e  scxt 0xfe10,#0xfb88
0eb2a2  nop
0eb2a4  push r2
0eb2a6  sub 0xf992,0xff1e
0eb2aa  jbc 0xfdd4.0x3,0x0eb308
0eb2ae  mov r2,0xf050
0eb2b2  cmp r2,0xf98e
0eb2b6  jmpr cc_EQ,0x0eb2c4
0eb2b8  extr #0x1
0eb2ba  mov 0xf98e,0xfe50
0eb2be  mov 0xf990,0xff1c
0eb2c2  jmpr cc_UC,0x0eb312
0eb2c4  LAB_0eb2c4: sub 0xf990,0xff1e
0eb2c8  jnb 0xfdd4.0x9,0x0eb2da
0eb2cc  jb 0xfda6.0x9,0x0eb2d4
0eb2d0  mov r2,#0x5
0eb2d2  jmpr cc_UC,0x0eb2de
0eb2d4  LAB_0eb2d4: mov r2,#0xb7
0eb2d8  jmpr cc_UC,0x0eb2de
0eb2da  LAB_0eb2da: mov r2,#0xb7
0eb2de  LAB_0eb2de: cmp r2,0xf990
0eb2e2  jmpr cc_NC,0x0eb312
0eb2e4  extr #0x1
0eb2e6  bclr 0xff70.0x6
0eb2e8  bclr 0xff68.0x6
0eb2ea  extr #0x1
0eb2ec  bclr 0xff6c.0x6
0eb2ee  extr #0x1
0eb2f0  bclr 0xff84.0x6
0eb2f2  bclr 0xff96.0x6
0eb2f4  bclr 0xff66.0x6
0eb2f6  bclr 0xff64.0x6
0eb2f8  bclr 0xff44.0x6
0eb2fa  bclr 0xff50.0x6
0eb2fc  bclr 0xff20.0x6
0eb2fe  bset 0xfdd4.0x7
0eb300  bset 0xfdd4.0x6
0eb302  sub 0xf99a,0xff1e
0eb306  jmpr cc_UC,0x0eb312
0eb308  LAB_0eb308: extr #0x1
0eb30a  mov 0xf98e,0xfe50
0eb30e  mov 0xf990,0xff1c
0eb312  LAB_0eb312: pop r2
0eb314  pop 0xfe10
0eb316  reti
*/
