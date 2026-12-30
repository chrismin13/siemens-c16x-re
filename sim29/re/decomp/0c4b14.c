// lam_diag_inhibit_100ms @ 0c4b14  (124 bytes)

/* 100 ms (0d2992) aggregates sensor/MAF/TPS/L2/injector fault flags into lambda diagnostic inhibit
   flag in 0xFD4A */

void lam_diag_inhibit_100ms(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = v_sys_cfg_flags;
  if (((((uVar2 & 0x2000) == 0) && (uVar2 = v_air_maf_fault_flags, (uVar2 & 0x100) == 0)) &&
      (uVar2 = v_mon_flags_fd52, (uVar2 & 0x10) == 0)) &&
     (((uVar2 = DAT_00fd78, (uVar2 & 0x800) == 0 && (uVar2 = v_mon_flags_fd2c, (uVar2 & 0x40) == 0))
      && ((uVar2 = v_sys_cfg_flags, (uVar2 & 0x80) == 0 &&
          (uVar2 = DAT_00fd72, (uVar2 & 0x100) == 0)))))) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar2 = PSW;
  if ((((uVar2 & 0x40) == 0) && (uVar2 = v_mon_flags_fd5c, (uVar2 & 0x200) == 0)) &&
     ((uVar2 = v_ign_coil_fault_flags, (uVar2 & 0x200) == 0 &&
      ((((uVar2 = v_vid_o2_flags, (uVar2 & 0x4000) == 0 &&
         (uVar2 = v_obd_lam_psp_flags, (uVar2 & 0x1000) == 0)) &&
        (uVar2 = DAT_00fdf8, (uVar2 & 4) == 0)) &&
       ((uVar2 = v_mon_flags_fd5c, (uVar2 & 0x8000) == 0 &&
        (uVar2 = v_obd_lam_psp_flags, (uVar2 & 0x800) == 0)))))))) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar1 = v_lam_flags_a;
  uVar3 = PSW;
  uVar2 = v_lam_flags_a;
  v_lam_flags_a = uVar2 & 0xffdf | ((uVar3 & 0x40) >> 6) << 5;
  uVar1 = DAT_00cee0;
  DAT_00cee2 = uVar1;
  return;
}


/* ---- disassembly ----
0c4b14  mov [-r0],r9
0c4b16  jb 0xfdf4.0xd,0x0c4b40
0c4b1a  jmpr cc_UC,0x0c4b1c
0c4b1c  LAB_0c4b1c: jb 0xfd50.0x8,0x0c4b40
0c4b20  jmpr cc_UC,0x0c4b22
0c4b22  LAB_0c4b22: jb 0xfd52.0x4,0x0c4b40
0c4b26  jmpr cc_UC,0x0c4b28
0c4b28  LAB_0c4b28: jb 0xfd78.0xb,0x0c4b40
0c4b2c  jmpr cc_UC,0x0c4b2e
0c4b2e  LAB_0c4b2e: jb 0xfd2c.0x6,0x0c4b40
0c4b32  jmpr cc_UC,0x0c4b34
0c4b34  LAB_0c4b34: jb 0xfdf4.0x7,0x0c4b40
0c4b38  jmpr cc_UC,0x0c4b3a
0c4b3a  LAB_0c4b3a: jb 0xfd72.0x8,0x0c4b40
0c4b3e  jmpr cc_UC,0x0c4b44
0c4b40  LAB_0c4b40: bset 0xff10.0x6
0c4b42  jmpr cc_UC,0x0c4b46
0c4b44  LAB_0c4b44: bclr 0xff10.0x6
0c4b46  LAB_0c4b46: bmov r9.0x0,0xff10.0x6
0c4b4a  jb r9.0x0,0x0c4b7a
0c4b4e  jmpr cc_UC,0x0c4b50
0c4b50  LAB_0c4b50: jb 0xfd5c.0x9,0x0c4b7a
0c4b54  jmpr cc_UC,0x0c4b56
0c4b56  LAB_0c4b56: jb 0xfdf6.0x9,0x0c4b7a
0c4b5a  jmpr cc_UC,0x0c4b5c
0c4b5c  LAB_0c4b5c: jb 0xfd88.0xe,0x0c4b7a
0c4b60  jmpr cc_UC,0x0c4b62
0c4b62  LAB_0c4b62: jb 0xfd5e.0xc,0x0c4b7a
0c4b66  jmpr cc_UC,0x0c4b68
0c4b68  LAB_0c4b68: jb 0xfdf8.0x2,0x0c4b7a
0c4b6c  jmpr cc_UC,0x0c4b6e
0c4b6e  LAB_0c4b6e: jb 0xfd5c.0xf,0x0c4b7a
0c4b72  jmpr cc_UC,0x0c4b74
0c4b74  LAB_0c4b74: jb 0xfd5e.0xb,0x0c4b7a
0c4b78  jmpr cc_UC,0x0c4b7e
0c4b7a  LAB_0c4b7a: bset 0xff10.0x6
0c4b7c  jmpr cc_UC,0x0c4b80
0c4b7e  LAB_0c4b7e: bclr 0xff10.0x6
0c4b80  LAB_0c4b80: bmov 0xfd4a.0x5,0xff10.0x6
0c4b84  mov r4,0xcee0
0c4b88  mov 0xcee2,r4
0c4b8c  mov r9,[r0+]
0c4b8e  rets
*/
