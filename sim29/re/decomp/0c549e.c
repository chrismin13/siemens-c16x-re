// lam_cl_enable_coord @ 0c549e  (242 bytes)

/* 10 ms (0c4a30): coordinates closed-loop enable (0xFDAE.0), fault/DFCO inhibit (0xFDB0.5), and
   post-DFCO delay timer ([0xCE28+0x32], curve 0x93370) */

void lam_cl_enable_coord(void)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  ushort uVar6;
  
  sVar2 = v_lam_bank_ptr;
  uVar1 = v_misf_flags_b;
  if (((((((uVar1 & 0x10) == 0) && (uVar1 = v_ign_flags_b, (uVar1 & 0x100) == 0)) &&
        (uVar1 = v_inj_cut_flags, (uVar1 & 0x1000) == 0)) &&
       ((uVar1 = v_mon_state_flags, (uVar1 & 0x100) == 0 &&
        (uVar1 = v_lam_flags_a, (uVar1 & 8) == 0)))) &&
      (((uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x400) == 0 &&
        ((uVar1 = v_vid_o2_flags, (uVar1 & 0x100) == 0 && (uVar1 = DAT_00fdf8, (uVar1 & 0x40) == 0))
        )) && (uVar1 = DAT_00fdf8, (uVar1 & 0x80) == 0)))) && (uVar1 = DAT_00fdf8, (uVar1 & 8) == 0)
     ) {
    uVar1 = v_lam_o2_flags;
    v_lam_o2_flags = uVar1 & 0xffdf;
  }
  else {
    uVar1 = v_lam_o2_flags;
    v_lam_o2_flags = uVar1 | 0x20;
  }
  uVar4 = v_rpm_u8;
  uVar6 = lib_step1d_u16_x8(0x7370,uVar4);
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = sVar2 + 0x32;
    if (*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) == 0) {
      uVar1 = v_lam_cl_flags;
      v_lam_cl_flags = uVar1 | 0x400;
    }
    else {
      *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + -1;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar2 + 0x32U & 0x3fff) + 0xf0000) = DAT_0f1b02;
    uVar1 = v_lam_cl_flags;
    v_lam_cl_flags = uVar1 & 0xfbff;
  }
  uVar1 = v_eng_state_flags;
  if ((((((((uVar1 & 0x100) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x200) == 0)) &&
         (uVar1 = DAT_00fd74, (uVar1 & 0x800) == 0)) &&
        (((bVar5 = v_rpm_u8, DAT_0f1b1f < bVar5 &&
          (uVar1 = v_eng_state_flags, (uVar1 & 0x4000) == 0)) &&
         ((uVar1 = v_lam_flags_a, (uVar1 & 8) == 0 &&
          ((uVar1 = v_knk_flags_b, (uVar1 & 0x2000) == 0 &&
           (uVar1 = v_inj_cut_flags, (uVar1 & 0x10) == 0)))))))) &&
       (uVar1 = v_eng_state_flags, (uVar1 & 0x2000) == 0)) &&
      (((uVar1 = v_eng_state_flags, (uVar1 & 0x400) != 0 &&
        (uVar1 = v_knk_flags_b, (uVar1 & 0x100) != 0)) ||
       ((uVar1 = v_eng_state_flags, (uVar1 & 0x400) == 0 &&
        (uVar1 = v_knk_flags_b, (uVar1 & 0x80) != 0)))))) &&
     (((uVar1 = v_air_charge, uVar6 < uVar1 &&
       ((uVar1 = v_lam_flags_b, (uVar1 & 0x800) != 0 ||
        ((uVar1 = v_lam_flags_a, (uVar1 & 8) == 0 && (uVar1 = DAT_00ceaa, (uVar1 & 0x100) != 0))))))
      && ((uVar1 = v_lam_cl_flags, (uVar1 & 0x400) != 0 &&
          ((uVar1 = v_lam_purge_flags, (uVar1 & 0x2000) == 0 &&
           (uVar1 = v_lam_o2_flags, (uVar1 & 0x20) == 0)))))))) {
    uVar1 = v_lam_flags_a;
    if (((uVar1 & 8) == 0) && (cVar3 = DAT_00d2a8, cVar3 != '\0')) {
      uVar1 = v_lam_cl_flags;
      v_lam_cl_flags = uVar1 & 0xfffe;
      uVar1 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar1 | 0x20;
    }
    else {
      uVar1 = v_lam_cl_flags;
      v_lam_cl_flags = uVar1 | 1;
      uVar1 = v_lam_o2_flags;
      v_lam_o2_flags = uVar1 | 0x10;
      uVar1 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar1 & 0xffdf;
    }
  }
  else {
    uVar1 = v_lam_cl_flags;
    v_lam_cl_flags = uVar1 & 0xfffe;
    uVar1 = v_lam_adapt_flags;
    v_lam_adapt_flags = uVar1 & 0xffdf;
  }
  return;
}


/* ---- disassembly ----
0c549e  mov [-r0],r9
0c54a0  mov [-r0],r8
0c54a2  mov [-r0],r6
0c54a4  mov r9,0xd008
0c54a8  jb 0xfd56.0x4,0x0c54d4
0c54ac  jb 0xfd3a.0x8,0x0c54d4
0c54b0  jb 0xfd3e.0xc,0x0c54d4
0c54b4  jb 0xfd5a.0x8,0x0c54d4
0c54b8  jb 0xfd4a.0x3,0x0c54d4
0c54bc  jb 0xfdf6.0xa,0x0c54d4
0c54c0  jb 0xfd88.0x8,0x0c54d4
0c54c4  jb 0xfdf8.0x6,0x0c54d4
0c54c8  jb 0xfdf8.0x7,0x0c54d4
0c54cc  jb 0xfdf8.0x3,0x0c54d4
0c54d0  bclr 0xfdb0.0x5
0c54d2  jmpr cc_UC,0x0c54d6
0c54d4  LAB_0c54d4: bset 0xfdb0.0x5
0c54d6  LAB_0c54d6: mov r12,#0x7370
0c54da  movbz r13,0xe2c0
0c54de  calls 0x098332
0c54e2  mov r8,r4
0c54e4  jb 0xfd30.0xd,0x0c5500
0c54e8  mov r6,r9
0c54ea  add r6,#0x32
0c54ee  mov r4,[r6]
0c54f0  cmp r4,#0x0
0c54f2  jmpr cc_NE,0x0c54f8
0c54f4  bset 0xfdae.0xa
0c54f6  jmpr cc_UC,0x0c550a
0c54f8  LAB_0c54f8: mov r4,[r6]
0c54fa  sub r4,#0x1
0c54fc  mov [r6],r4
0c54fe  jmpr cc_UC,0x0c550a
0c5500  LAB_0c5500: mov r4,0x1b02
0c5504  mov [r9+#0x32],r4
0c5508  bclr 0xfdae.0xa
0c550a  LAB_0c550a: jb 0xfd30.0x8,0x0c5584
0c550e  jb 0xfd30.0x9,0x0c5584
0c5512  jb 0xfd74.0xb,0x0c5584
0c5516  movb RL4,0xe2c0
0c551a  cmpb RL4,0x1b1f
0c551e  jmpr cc_ULE,0x0c5584
0c5520  jb 0xfd30.0xe,0x0c5584
0c5524  jb 0xfd4a.0x3,0x0c5584
0c5528  jb 0xfd48.0xd,0x0c5584
0c552c  jb 0xfd3e.0x4,0x0c5584
0c5530  jb 0xfd30.0xd,0x0c5584
0c5534  jnb 0xfd30.0xa,0x0c553c
0c5538  jb 0xfd48.0x8,0x0c5544
0c553c  LAB_0c553c: jb 0xfd30.0xa,0x0c5584
0c5540  jnb 0xfd48.0x7,0x0c5584
0c5544  LAB_0c5544: cmp r8,0xd046
0c5548  jmpr cc_NC,0x0c5584
0c554a  jb 0xfd4c.0xb,0x0c555e
0c554e  jb 0xfd4a.0x3,0x0c5584
0c5552  mov r4,0xceaa
0c5556  and r4,#0x100
0c555a  cmp r4,#0x0
0c555c  jmpr cc_EQ,0x0c5584
0c555e  LAB_0c555e: jnb 0xfdae.0xa,0x0c5584
0c5562  jb 0xfdb4.0xd,0x0c5584
0c5566  jb 0xfdb0.0x5,0x0c5584
0c556a  jb 0xfd4a.0x3,0x0c557c
0c556e  movb RL4,0xd2a8
0c5572  cmpb RL4,#0x0
0c5574  jmpr cc_EQ,0x0c557c
0c5576  bclr 0xfdae.0x0
0c5578  bset 0xfdb6.0x5
0c557a  jmpr cc_UC,0x0c5588
0c557c  LAB_0c557c: bset 0xfdae.0x0
0c557e  bset 0xfdb0.0x4
0c5580  bclr 0xfdb6.0x5
0c5582  jmpr cc_UC,0x0c5588
0c5584  LAB_0c5584: bclr 0xfdae.0x0
0c5586  bclr 0xfdb6.0x5
0c5588  LAB_0c5588: mov r6,[r0+]
0c558a  mov r8,[r0+]
0c558c  mov r9,[r0+]
0c558e  rets
*/
