// obd_lamp_ctrl @ 0d54d4  (352 bytes)

/* CORRECTS diag_devctl_session_check: decides every 250 ms (task 0x39) whether the engine warning
   lamp (FD7A.0, output fault P0650) and the service lamp (FDC2.0) are on. Engine lamp: on with the
   engine stopped (bulb check) or for faults with lamp request, blinking while coils are cut for
   misfire (FD58.9). Service lamp: other faults, held off while the engine lamp is on. Also carries
   out tester $AE 10/01 and 10/02 and ends them with E3 when the engine turns. Not run while blink
   codes are shown (FD46.10) or with ignition off */

void obd_lamp_ctrl(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  undefined4 uVar4;
  
  v_eng_flags2 = v_eng_flags2 & 0xfffe;
  DAT_00fd78 = DAT_00fd78 & 0x7fff;
  DAT_00fd7a = DAT_00fd7a & 0xfffe;
  uVar4 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  if (((DAT_00fd46 & 0x400) != 0) ||
     (uVar4 = CONCAT22(DAT_00d0f8,DAT_00d0f6), (v_pwr_flags & 0x800) == 0)) goto LAB_0d5630;
  bVar3 = obd_mil_status_summary();
  uVar1 = v_eng_flags2 & 0xfffe;
  v_eng_flags2 = uVar1 | (PSW & 8) >> 3 ^ 1;
  uVar2 = (PSW & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar2 << 6;
  DAT_00fd78 = DAT_00fd78 & 0x7fff | uVar2 << 0xf;
  if (((v_eng_flags & 1) == 0) && ((bVar3 & 4) == 0)) {
    if ((v_misf_map_flags & 0x200) == 0) {
      if (v_misf_cyl_cut_mask != '\0') {
        DAT_00fd7a = DAT_00fd7a | 1;
        goto LAB_0d553c;
      }
    }
    else {
LAB_0d552e:
      if ((v_odrvB_out & 0x200) == 0) goto LAB_0d553c;
    }
    DAT_00fdd2 = DAT_00fdd2 & 0xfdff;
    v_odrvB_out = v_odrvB_out & 0xfdff;
  }
  else {
    DAT_00fd7a = DAT_00fd7a | 1;
    if ((v_misf_map_flags & 0x200) != 0) goto LAB_0d552e;
LAB_0d553c:
    DAT_00fdd2 = DAT_00fdd2 | 0x200;
    v_odrvB_out = v_odrvB_out | 0x200;
  }
  if (uVar2 == 0) {
    if (((v_eng_flags & 1) == 0) || ((DAT_00c819 == '\0' && (v_flt_count == '\0')))) {
      if (((DAT_00fd7a & 1) != 0) || ((v_misf_map_flags & 0x200) != 0)) {
        v_eng_flags2 = uVar1;
      }
    }
    else {
      v_eng_flags2 = v_eng_flags2 | 1;
    }
  }
  uVar4 = lib_bitset_u32(0,0,1);
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  if ((DAT_00d0f6 & DAT_00d34a) != 0 || (DAT_00d0f8 & DAT_00d34c) != 0) {
    if ((bRam0917af & v_eng_flags) == 0) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
      diag_devctl_stop_all();
      uVar4 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      uVar4 = lib_bitset_u32(0,0,1);
      if (((ushort)uVar4 & DAT_00d34e) == 0 && ((ushort)((uint)uVar4 >> 0x10) & DAT_00d350) == 0) {
        DAT_00fd7a = DAT_00fd7a & 0xfffe;
        DAT_00fdd2 = DAT_00fdd2 & 0xfdff;
        v_odrvB_out = v_odrvB_out & 0xfdff;
      }
      else {
        DAT_00fd7a = DAT_00fd7a | 1;
        DAT_00fdd2 = DAT_00fdd2 | 0x200;
        v_odrvB_out = v_odrvB_out | 0x200;
      }
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  uVar4 = lib_bitset_u32(0,0,0);
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  if ((DAT_00d0f6 & DAT_00d34a) != 0 || (DAT_00d0f8 & DAT_00d34c) != 0) {
    if ((bRam0917a5 & v_eng_flags) == 0) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
      diag_devctl_stop_all();
      uVar4 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      uVar4 = lib_bitset_u32(0,0,0);
      if (((ushort)uVar4 & DAT_00d34e) == 0 && ((ushort)((uint)uVar4 >> 0x10) & DAT_00d350) == 0) {
        v_eng_flags2 = v_eng_flags2 & 0xfffe;
      }
      else {
        v_eng_flags2 = v_eng_flags2 | 1;
      }
    }
  }
LAB_0d5630:
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  return;
}


/* ---- disassembly ----
0d54d4  mov [-r0],r6
0d54d6  bclr 0xfdc2.0x0
0d54d8  bclr 0xfd78.0xf
0d54da  bclr 0xfd7a.0x0
0d54dc  jnb 0xfd46.0xa,0x0d54e4
0d54e0  jmpa cc_UC,0x0d5630
0d54e4  LAB_0d54e4: jb 0xfd8a.0xb,0x0d54ec
0d54e8  jmpa cc_UC,0x0d5630
0d54ec  LAB_0d54ec: calls 0x0b77d6
0d54f0  movb RL6,RL4
0d54f2  jnb r6.0x0,0x0d54fa
0d54f6  movb RL1,#0x1
0d54f8  jmpr cc_UC,0x0d54fc
0d54fa  LAB_0d54fa: movb RL1,#0x0
0d54fc  LAB_0d54fc: cmpb RL1,#0x0
0d54fe  bmovn 0xff10.0x6,0xff10.0x3
0d5502  bmov 0xfdc2.0x0,0xff10.0x6
0d5506  jnb r6.0x1,0x0d550e
0d550a  movb RL1,#0x1
0d550c  jmpr cc_UC,0x0d5510
0d550e  LAB_0d550e: movb RL1,#0x0
0d5510  LAB_0d5510: cmpb RL1,#0x0
0d5512  bmovn 0xff10.0x6,0xff10.0x3
0d5516  bmov 0xfd78.0xf,0xff10.0x6
0d551a  jb 0xfdbe.0x0,0x0d5522
0d551e  jnb r6.0x2,0x0d552a
0d5522  LAB_0d5522: bset 0xfd7a.0x0
0d5524  jnb 0xfd58.0x9,0x0d553c
0d5528  jmpr cc_UC,0x0d552e
0d552a  LAB_0d552a: jnb 0xfd58.0x9,0x0d5534
0d552e  LAB_0d552e: jnb 0xfdd0.0x9,0x0d553c
0d5532  jmpr cc_UC,0x0d5542
0d5534  LAB_0d5534: movb RL6,0xca93
0d5538  jmpr cc_EQ,0x0d5542
0d553a  bset 0xfd7a.0x0
0d553c  LAB_0d553c: bset 0xfdd2.0x9
0d553e  bset 0xfdd0.0x9
0d5540  jmpr cc_UC,0x0d5546
0d5542  LAB_0d5542: bclr 0xfdd2.0x9
0d5544  bclr 0xfdd0.0x9
0d5546  LAB_0d5546: jb 0xfd78.0xf,0x0d5568
0d554a  jnb 0xfdbe.0x0,0x0d555e
0d554e  movb RL6,0xc819
0d5552  jmpr cc_NE,0x0d555a
0d5554  movb RL1,0xc81a
0d5558  jmpr cc_EQ,0x0d555e
0d555a  LAB_0d555a: bset 0xfdc2.0x0
0d555c  jmpr cc_UC,0x0d5568
0d555e  LAB_0d555e: jb 0xfd7a.0x0,0x0d5566
0d5562  jnb 0xfd58.0x9,0x0d5568
0d5566  LAB_0d5566: bclr 0xfdc2.0x0
0d5568  LAB_0d5568: mov r12,#0x0
0d556a  mov r13,#0x0
0d556c  mov r14,#0x1
0d556e  calls 0x0ae07a
0d5572  mov 0xd0f6,r4
0d5576  mov 0xd0f8,r5
0d557a  and r4,0xd34a
0d557e  and r5,0xd34c
0d5582  or r4,r5
0d5584  jmpr cc_EQ,0x0d55d0
0d5586  movbz r6,0x97af
0d558a  and r6,0xfdbe
0d558e  jmpr cc_EQ,0x0d55be
0d5590  mov r12,#0x0
0d5592  mov r13,#0x0
0d5594  mov r14,#0x1
0d5596  calls 0x0ae07a
0d559a  mov 0xd0f6,r4
0d559e  mov 0xd0f8,r5
0d55a2  and r4,0xd34e
0d55a6  and r5,0xd350
0d55aa  or r4,r5
0d55ac  jmpr cc_EQ,0x0d55b6
0d55ae  bset 0xfd7a.0x0
0d55b0  bset 0xfdd2.0x9
0d55b2  bset 0xfdd0.0x9
0d55b4  jmpr cc_UC,0x0d55d0
0d55b6  LAB_0d55b6: bclr 0xfd7a.0x0
0d55b8  bclr 0xfdd2.0x9
0d55ba  bclr 0xfdd0.0x9
0d55bc  jmpr cc_UC,0x0d55d0
0d55be  LAB_0d55be: movb RL6,#0x3
0d55c0  movb 0xd0cd,RL6
0d55c4  movb 0xd0ce,0xff1c
0d55c8  calls 0x0ae094
0d55cc  calls 0x0b908a
0d55d0  LAB_0d55d0: mov r12,#0x0
0d55d2  mov r13,#0x0
0d55d4  mov r14,#0x0
0d55d6  calls 0x0ae07a
0d55da  mov 0xd0f6,r4
0d55de  mov 0xd0f8,r5
0d55e2  and r4,0xd34a
0d55e6  and r5,0xd34c
0d55ea  or r4,r5
0d55ec  jmpr cc_EQ,0x0d5630
0d55ee  movbz r6,0x97a5
0d55f2  and r6,0xfdbe
0d55f6  jmpr cc_EQ,0x0d561e
0d55f8  mov r12,#0x0
0d55fa  mov r13,#0x0
0d55fc  mov r14,#0x0
0d55fe  calls 0x0ae07a
0d5602  mov 0xd0f6,r4
0d5606  mov 0xd0f8,r5
0d560a  and r4,0xd34e
0d560e  and r5,0xd350
0d5612  or r4,r5
0d5614  jmpr cc_EQ,0x0d561a
0d5616  bset 0xfdc2.0x0
0d5618  jmpr cc_UC,0x0d5630
0d561a  LAB_0d561a: bclr 0xfdc2.0x0
0d561c  jmpr cc_UC,0x0d5630
0d561e  LAB_0d561e: movb RL6,#0x3
0d5620  movb 0xd0cd,RL6
0d5624  movb 0xd0ce,0xff1c
0d5628  calls 0x0ae094
0d562c  calls 0x0b908a
0d5630  LAB_0d5630: mov r6,[r0+]
0d5632  rets
*/
