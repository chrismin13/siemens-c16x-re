// thr_adapt_boot_init @ 0d5076  (178 bytes)

/* Boot init (0dd90c): samples initial TPS1/TPS2 ADC 0xD4EE/0xD4EA -> 0xD2F6/0xD2F8; if NVM
   unadapted (0xFD78.14 or 0xFDF8.5), loads default closed (0xF211C/E) & limp-home (0xF2130/2) stops
   into 0xE780..0xE78A */

void thr_adapt_boot_init(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 | 0x80;
  uVar2 = DAT_00f6ea;
  DAT_00f6e0 = uVar2;
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 | 0x20;
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 | 0x40;
  uVar1 = DAT_00d4ee;
  v_tps1_adc = uVar1 & 0x3ff;
  uVar1 = DAT_00d4ea;
  v_tps2_adc = uVar1 & 0x3ff;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar1 = PSW;
  if (((uVar1 & 0x40) != 0) && (uVar1 = DAT_00fd7a, (uVar1 & 0x1000) == 0)) {
    uVar1 = DAT_00fd78;
    DAT_00fd78 = uVar1 | 0x4000;
  }
  uVar1 = DAT_00fd78;
  if (((uVar1 & 0x4000) == 0) && (uVar1 = DAT_00fdf8, (uVar1 & 0x20) == 0)) {
    uVar1 = DAT_00fd7a;
    if ((uVar1 & 0x1000) == 0) {
      uVar1 = DAT_00fd7a;
      DAT_00fd7a = uVar1 | 0x2000;
    }
  }
  else {
    sys_ram_csum_write_u16(0xe788,c_thr_lh1_def);
    sys_ram_csum_write_u16(0xe78a,c_thr_lh2_def);
    sys_ram_csum_write_u16(0xe784,c_thr_stop1_lo_def);
    sys_ram_csum_write_u16(0xe786,c_thr_stop2_lo_def);
    sys_ram_csum_write_u16(0xe780,c_thr_stop1_lo_def);
    sys_ram_csum_write_u16(0xe782,c_thr_stop2_lo_def);
  }
  v_thr_adapt_state = 2;
  DAT_00f6ec = 0;
  uVar1 = DAT_00f6e0;
  DAT_00f6e4 = uVar1 >> 2;
  DAT_00f6e2 = uVar1 >> 2;
  return;
}


/* ---- disassembly ----
0d5076  bset 0xfd7a.0x7
0d5078  mov r4,0xf6ea
0d507c  mov 0xf6e0,r4
0d5080  bset 0xfd7a.0x5
0d5082  bset 0xfd7a.0x6
0d5084  mov r5,0xd4ee
0d5088  and r5,#0x3ff
0d508c  mov 0xd2f6,r5
0d5090  mov r2,0xd4ea
0d5094  and r2,#0x3ff
0d5098  mov 0xd2f8,r2
0d509c  mov r3,0x64a2
0d50a0  mov r1,[r3]
0d50a2  shr r1,#0x8
0d50a4  and r1,#0x1
0d50a6  cmp r1,#0x0
0d50a8  bmovn 0xff10.0x6,0xff10.0x3
0d50ac  jnb 0xff10.0x6,0x0d50b6
0d50b0  jb 0xfd7a.0xc,0x0d50b6
0d50b4  bset 0xfd78.0xe
0d50b6  LAB_0d50b6: jb 0xfd78.0xe,0x0d50be
0d50ba  jnb 0xfdf8.0x5,0x0d5108
0d50be  LAB_0d50be: mov r12,#0xe788
0d50c2  mov r13,0x2130
0d50c6  calls 0x09aa3e
0d50ca  mov r12,#0xe78a
0d50ce  mov r13,0x2132
0d50d2  calls 0x09aa3e
0d50d6  mov r12,#0xe784
0d50da  mov r13,0x211c
0d50de  calls 0x09aa3e
0d50e2  mov r12,#0xe786
0d50e6  mov r13,0x211e
0d50ea  calls 0x09aa3e
0d50ee  mov r12,#0xe780
0d50f2  mov r13,0x211c
0d50f6  calls 0x09aa3e
0d50fa  mov r12,#0xe782
0d50fe  mov r13,0x211e
0d5102  calls 0x09aa3e
0d5106  jmpr cc_UC,0x0d510e
0d5108  LAB_0d5108: jb 0xfd7a.0xc,0x0d510e
0d510c  bset 0xfd7a.0xd
0d510e  LAB_0d510e: mov r4,#0x2
0d5110  mov 0xd300,r4
0d5114  mov 0xf6ec,0xff1c
0d5118  mov r5,0xf6e0
0d511c  shr r5,#0x2
0d511e  mov 0xf6e4,r5
0d5122  mov 0xf6e2,r5
0d5126  rets
*/
