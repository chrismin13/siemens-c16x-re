// ign_cyl_angle_final_lo @ 0dc0f0  (916 bytes)

/* normal-running final angle per cylinder: min(max(C906 + knock + trims, C1B9), max(C927, C1B9))
   when trims=0 (nonzero trims bypass both limits). Segment task 0x03 and from 0dc484 below 3008 rpm
    */

void ign_cyl_angle_final_lo(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  ushort uVar8;
  
  if ((DAT_00fd82 & 0x1000) == 0) {
    if (((v_tq_ctrl_flags & 2) != 0) && ((DAT_00fd82 & 0x800) == 0)) {
      v_ign_cyl_cap = v_ign_tq_angle;
      if (v_ign_tq_angle <= v_ign_angle_latest) {
        v_ign_cyl_cap = v_ign_angle_latest;
      }
      if (c_ign_fixed_angle_en == '\0') {
        cVar5 = lib_step1d_u8_x8(0xa84a,v_rpm32);
        cVar6 = lib_step2d_u8_x8y8(0xa83e,v_rpm32,0);
        cVar7 = lib_add_sat_s8((short)(char)c_ign_ofs_cyl1,(short)DAT_07009b._1_1_);
        if ((DAT_00fd82 & 8) == 0) {
          cVar6 = lib_add_sat_s8((short)cVar7,(short)cVar6);
        }
        else {
          cVar6 = lib_add_sat_s8((short)cVar6,(short)cVar5);
          cVar6 = lib_add_sat_s8((short)cVar7,(short)cVar6);
        }
        cVar6 = lib_add_sat_s8((short)v_knk_retard_cyl_s,(short)cVar6);
        DAT_00cc27 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar6);
        bVar4 = v_ign_angle_latest;
        if (v_ign_angle_latest <= DAT_00cc27) {
          bVar4 = DAT_00cc27;
        }
        v_ign_cyl1 = DAT_00cc27;
        if ((cVar7 == '\0') && (v_ign_cyl1 = bVar4, v_ign_cyl_cap <= bVar4)) {
          v_ign_cyl1 = v_ign_cyl_cap;
        }
        uVar8 = (ushort)v_ign_cyl1;
        DAT_00cd2e = ~v_ign_cyl1;
        cVar6 = lib_step2d_u8_x8y8(0xa83e,v_rpm32,1);
        cVar7 = lib_add_sat_s8((short)c_ign_ofs_cyl1._1_1_,(short)DAT_07009b._1_1_);
        if ((DAT_00fd82 & 8) == 0) {
          cVar6 = lib_add_sat_s8((short)cVar7,(short)cVar6);
        }
        else {
          cVar6 = lib_add_sat_s8((short)cVar6,(short)cVar5);
          cVar6 = lib_add_sat_s8((short)cVar7,(short)cVar6);
        }
        cVar6 = lib_add_sat_s8((short)DAT_00cb7c,(short)cVar6);
        DAT_00cc28 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar6);
        bVar4 = v_ign_angle_latest;
        if (v_ign_angle_latest <= DAT_00cc28) {
          bVar4 = DAT_00cc28;
        }
        v_ign_cyl3_idx1 = DAT_00cc28;
        if ((cVar7 == '\0') && (v_ign_cyl3_idx1 = bVar4, v_ign_cyl_cap <= bVar4)) {
          v_ign_cyl3_idx1 = v_ign_cyl_cap;
        }
        uVar2 = (ushort)v_ign_cyl3_idx1;
        DAT_00cd2f = ~v_ign_cyl3_idx1;
        cVar6 = lib_step2d_u8_x8y8(0xa83e,v_rpm32,2);
        cVar7 = lib_add_sat_s8((short)c_ign_ofs_cyl4,(short)DAT_07009b._1_1_);
        if ((DAT_00fd82 & 8) == 0) {
          cVar6 = lib_add_sat_s8((short)cVar7,(short)cVar6);
        }
        else {
          cVar6 = lib_add_sat_s8((short)cVar6,(short)cVar5);
          cVar6 = lib_add_sat_s8((short)cVar7,(short)cVar6);
        }
        cVar6 = lib_add_sat_s8((short)DAT_00cb7d,(short)cVar6);
        DAT_00cc29 = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar6);
        bVar4 = v_ign_angle_latest;
        if (v_ign_angle_latest <= DAT_00cc29) {
          bVar4 = DAT_00cc29;
        }
        v_ign_cyl4_idx2 = DAT_00cc29;
        if ((cVar7 == '\0') && (v_ign_cyl4_idx2 = bVar4, v_ign_cyl_cap <= bVar4)) {
          v_ign_cyl4_idx2 = v_ign_cyl_cap;
        }
        uVar3 = (ushort)v_ign_cyl4_idx2;
        DAT_00cd30 = ~v_ign_cyl4_idx2;
        cVar6 = lib_step2d_u8_x8y8(0xa83e,v_rpm32,3);
        cVar7 = lib_add_sat_s8((short)c_ign_ofs_cyl2,(short)DAT_07009b._1_1_);
        if ((DAT_00fd82 & 8) == 0) {
          cVar5 = lib_add_sat_s8((short)cVar7,(short)cVar6);
        }
        else {
          cVar5 = lib_add_sat_s8((short)cVar6,(short)cVar5);
          cVar5 = lib_add_sat_s8((short)cVar7,(short)cVar5);
        }
        cVar5 = lib_add_sat_s8((short)DAT_00cb7e,(short)cVar5);
        DAT_00cc2e = lib_add_u8_s8_sat_u8(v_ign_adv,(short)cVar5);
        bVar4 = v_ign_angle_latest;
        if (v_ign_angle_latest <= DAT_00cc2e) {
          bVar4 = DAT_00cc2e;
        }
        v_ign_cyl2_idx3 = DAT_00cc2e;
        if ((cVar7 == '\0') && (v_ign_cyl2_idx3 = bVar4, v_ign_cyl_cap <= bVar4)) {
          v_ign_cyl2_idx3 = v_ign_cyl_cap;
        }
        DAT_00cd31 = ~v_ign_cyl2_idx3;
        v_ign_angle_avg = (byte)(uVar8 + uVar2 + uVar3 + (ushort)v_ign_cyl2_idx3 >> 2);
      }
      else {
        v_ign_cyl4_idx2 = c_ign_angle_fixed;
        v_ign_cyl3_idx1 = c_ign_angle_fixed;
        v_ign_cyl1 = c_ign_angle_fixed;
        v_ign_cyl2_idx3 = c_ign_angle_fixed;
        v_ign_angle_avg = c_ign_angle_fixed;
        uVar8 = 0;
        do {
          (&DAT_00cd2e)[uVar8] = ~c_ign_angle_fixed;
          bVar1 = (short)uVar8 < 3;
          uVar8 = uVar8 + 1;
        } while (bVar1);
      }
    }
  }
  else if ((bRam09190d & v_eng_flags) == 0) {
    DAT_00d0cd = 3;
    DAT_00d0ce = 0;
    diag_devctl_abort_e3();
  }
  else {
    v_ign_cyl4_idx2 = DAT_00cc1d;
    v_ign_cyl3_idx1 = DAT_00cc1d;
    v_ign_cyl1 = DAT_00cc1d;
    v_ign_cyl2_idx3 = DAT_00cc1d;
    v_ign_angle_avg = DAT_00cc1d;
    uVar8 = 0;
    do {
      (&DAT_00cd2e)[uVar8] = ~DAT_00cc1d;
      bVar1 = (short)uVar8 < 3;
      uVar8 = uVar8 + 1;
    } while (bVar1);
  }
  return;
}


/* ---- disassembly ----
0dc0f0  mov [-r0],r8
0dc0f2  mov [-r0],r7
0dc0f4  mov [-r0],r6
0dc0f6  jnb 0xfd82.0xc,0x0dc0fe
0dc0fa  jmpa cc_UC,0x0dc43a
0dc0fe  LAB_0dc0fe: jb 0xfd6c.0x1,0x0dc106
0dc102  jmpa cc_UC,0x0dc47c
0dc106  LAB_0dc106: jnb 0xfd82.0xb,0x0dc10e
0dc10a  jmpa cc_UC,0x0dc47c
0dc10e  LAB_0dc10e: movb RL1,0xc927
0dc112  cmpb RL1,0xc1b9
0dc116  jmpr cc_ULE,0x0dc11e
0dc118  movb RL6,0xc927
0dc11c  jmpr cc_UC,0x0dc122
0dc11e  LAB_0dc11e: movb RL6,0xc1b9
0dc122  LAB_0dc122: movb 0xcc1e,RL6
0dc126  movb RL7,0x491
0dc12a  jmpa cc_NE,0x0dc410
0dc12e  mov r12,#0xa84a
0dc132  movbz r13,0xcada
0dc136  calls 0x0a3fdc
0dc13a  movb RL1,RL4
0dc13c  mov r8,r1
0dc13e  mov r12,#0xa83e
0dc142  movbz r13,0xcada
0dc146  mov r14,#0x0
0dc148  calls 0x0a4084
0dc14c  movb RL6,RL4
0dc14e  mov r1,r8
0dc150  movbs r12,0x9d
0dc154  movbs r13,0x9c
0dc158  calls 0x0a4232
0dc15c  movb RL7,RL4
0dc15e  mov r1,r8
0dc160  jb 0xfd82.0x3,0x0dc174
0dc164  mov r8,r1
0dc166  movbs r12,RL7
0dc168  movbs r13,RL6
0dc16a  calls 0x0a4232
0dc16e  movb RL6,RL4
0dc170  mov r1,r8
0dc172  jmpr cc_UC,0x0dc18a
0dc174  LAB_0dc174: movbs r12,RL6
0dc176  mov r8,r1
0dc178  movbs r13,RL1
0dc17a  calls 0x0a4232
0dc17e  movbs r13,RL4
0dc180  movbs r12,RL7
0dc182  calls 0x0a4232
0dc186  movb RL6,RL4
0dc188  mov r1,r8
0dc18a  LAB_0dc18a: mov r8,r1
0dc18c  movbs r12,0xcb7b
0dc190  movbs r13,RL6
0dc192  calls 0x0a4232
0dc196  movbs r13,RL4
0dc198  movbz r12,0xc906
0dc19c  calls 0x0a42b0
0dc1a0  movb 0xcc27,RL4
0dc1a4  mov r1,r8
0dc1a6  movb RL1,0xc1b9
0dc1aa  cmpb RL1,0xcc27
0dc1ae  jmpr cc_ULE,0x0dc1b6
0dc1b0  movb RL1,0xc1b9
0dc1b4  jmpr cc_UC,0x0dc1ba
0dc1b6  LAB_0dc1b6: movb RL1,0xcc27
0dc1ba  LAB_0dc1ba: movb RL6,RL1
0dc1bc  mov r1,r8
0dc1be  cmpb RL7,#0x0
0dc1c0  jmpr cc_EQ,0x0dc1cc
0dc1c2  movb RL6,0xcc27
0dc1c6  movb 0xcc24,RL6
0dc1ca  jmpr cc_UC,0x0dc1e0
0dc1cc  LAB_0dc1cc: mov r8,r1
0dc1ce  cmpb RL6,0xcc1e
0dc1d2  jmpr cc_NC,0x0dc1d6
0dc1d4  jmpr cc_UC,0x0dc1da
0dc1d6  LAB_0dc1d6: movb RL6,0xcc1e
0dc1da  LAB_0dc1da: movb 0xcc24,RL6
0dc1de  mov r1,r8
0dc1e0  LAB_0dc1e0: movbz r8,0xcc24
0dc1e4  movb RL6,0xcc24
0dc1e8  cplb RL6
0dc1ea  movb 0xcd2e,RL6
0dc1ee  mov r7,r1
0dc1f0  mov r12,#0xa83e
0dc1f4  movbz r13,0xcada
0dc1f8  mov r14,#0x1
0dc1fa  calls 0x0a4084
0dc1fe  movb RL6,RL4
0dc200  mov r1,r7
0dc202  mov [-r0],r1
0dc204  movbs r12,0x9e
0dc208  movbs r13,0x9c
0dc20c  calls 0x0a4232
0dc210  movb RL7,RL4
0dc212  mov r1,[r0+]
0dc214  jb 0xfd82.0x3,0x0dc228
0dc218  mov [-r0],r1
0dc21a  movbs r12,RL7
0dc21c  movbs r13,RL6
0dc21e  calls 0x0a4232
0dc222  movb RL6,RL4
0dc224  mov r1,[r0+]
0dc226  jmpr cc_UC,0x0dc23e
0dc228  LAB_0dc228: mov [-r0],r1
0dc22a  movbs r12,RL6
0dc22c  movbs r13,RL1
0dc22e  calls 0x0a4232
0dc232  movbs r13,RL4
0dc234  movbs r12,RL7
0dc236  calls 0x0a4232
0dc23a  movb RL6,RL4
0dc23c  mov r1,[r0+]
0dc23e  LAB_0dc23e: mov [-r0],r1
0dc240  movbs r12,0xcb7c
0dc244  movbs r13,RL6
0dc246  calls 0x0a4232
0dc24a  movbs r13,RL4
0dc24c  movbz r12,0xc906
0dc250  calls 0x0a42b0
0dc254  movb 0xcc28,RL4
0dc258  mov r1,[r0+]
0dc25a  mov r12,r1
0dc25c  movb RL1,0xc1b9
0dc260  cmpb RL1,0xcc28
0dc264  jmpr cc_ULE,0x0dc26c
0dc266  movb RL1,0xc1b9
0dc26a  jmpr cc_UC,0x0dc270
0dc26c  LAB_0dc26c: movb RL1,0xcc28
0dc270  LAB_0dc270: movb RL6,RL1
0dc272  mov r1,r12
0dc274  cmpb RL7,#0x0
0dc276  jmpr cc_EQ,0x0dc282
0dc278  movb RL6,0xcc28
0dc27c  movb 0xcc25,RL6
0dc280  jmpr cc_UC,0x0dc296
0dc282  LAB_0dc282: mov r7,r1
0dc284  cmpb RL6,0xcc1e
0dc288  jmpr cc_NC,0x0dc28c
0dc28a  jmpr cc_UC,0x0dc290
0dc28c  LAB_0dc28c: movb RL6,0xcc1e
0dc290  LAB_0dc290: movb 0xcc25,RL6
0dc294  mov r1,r7
0dc296  LAB_0dc296: movbz r6,0xcc25
0dc29a  add r8,r6
0dc29c  movb RL6,0xcc25
0dc2a0  cplb RL6
0dc2a2  movb 0xcd2f,RL6
0dc2a6  mov r7,r1
0dc2a8  mov r12,#0xa83e
0dc2ac  movbz r13,0xcada
0dc2b0  mov r14,#0x2
0dc2b2  calls 0x0a4084
0dc2b6  movb RL6,RL4
0dc2b8  mov r1,r7
0dc2ba  mov [-r0],r1
0dc2bc  movbs r12,0x9f
0dc2c0  movbs r13,0x9c
0dc2c4  calls 0x0a4232
0dc2c8  movb RL7,RL4
0dc2ca  mov r1,[r0+]
0dc2cc  jb 0xfd82.0x3,0x0dc2e0
0dc2d0  mov [-r0],r1
0dc2d2  movbs r12,RL7
0dc2d4  movbs r13,RL6
0dc2d6  calls 0x0a4232
0dc2da  movb RL6,RL4
0dc2dc  mov r1,[r0+]
0dc2de  jmpr cc_UC,0x0dc2f6
0dc2e0  LAB_0dc2e0: mov [-r0],r1
0dc2e2  movbs r12,RL6
0dc2e4  movbs r13,RL1
0dc2e6  calls 0x0a4232
0dc2ea  movbs r13,RL4
0dc2ec  movbs r12,RL7
0dc2ee  calls 0x0a4232
0dc2f2  movb RL6,RL4
0dc2f4  mov r1,[r0+]
0dc2f6  LAB_0dc2f6: mov [-r0],r1
0dc2f8  movbs r12,0xcb7d
0dc2fc  movbs r13,RL6
0dc2fe  calls 0x0a4232
0dc302  movbs r13,RL4
0dc304  movbz r12,0xc906
0dc308  calls 0x0a42b0
0dc30c  movb 0xcc29,RL4
0dc310  mov r1,[r0+]
0dc312  mov r12,r1
0dc314  movb RL1,0xc1b9
0dc318  cmpb RL1,0xcc29
0dc31c  jmpr cc_ULE,0x0dc324
0dc31e  movb RL1,0xc1b9
0dc322  jmpr cc_UC,0x0dc328
0dc324  LAB_0dc324: movb RL1,0xcc29
0dc328  LAB_0dc328: movb RL6,RL1
0dc32a  mov r1,r12
0dc32c  cmpb RL7,#0x0
0dc32e  jmpr cc_EQ,0x0dc33a
0dc330  movb RL6,0xcc29
0dc334  movb 0xcc26,RL6
0dc338  jmpr cc_UC,0x0dc34e
0dc33a  LAB_0dc33a: mov r7,r1
0dc33c  cmpb RL6,0xcc1e
0dc340  jmpr cc_NC,0x0dc344
0dc342  jmpr cc_UC,0x0dc348
0dc344  LAB_0dc344: movb RL6,0xcc1e
0dc348  LAB_0dc348: movb 0xcc26,RL6
0dc34c  mov r1,r7
0dc34e  LAB_0dc34e: movbz r6,0xcc26
0dc352  add r8,r6
0dc354  movb RL6,0xcc26
0dc358  cplb RL6
0dc35a  movb 0xcd30,RL6
0dc35e  mov r7,r1
0dc360  mov r12,#0xa83e
0dc364  movbz r13,0xcada
0dc368  mov r14,#0x3
0dc36a  calls 0x0a4084
0dc36e  movb RL6,RL4
0dc370  mov r1,r7
0dc372  mov [-r0],r1
0dc374  movbs r12,0xa0
0dc378  movbs r13,0x9c
0dc37c  calls 0x0a4232
0dc380  movb RL7,RL4
0dc382  mov r1,[r0+]
0dc384  jb 0xfd82.0x3,0x0dc394
0dc388  movbs r12,RL7
0dc38a  movbs r13,RL6
0dc38c  calls 0x0a4232
0dc390  movb RL6,RL4
0dc392  jmpr cc_UC,0x0dc3aa
0dc394  LAB_0dc394: mov [-r0],r1
0dc396  movbs r12,RL6
0dc398  mov r1,[r0+]
0dc39a  movbs r13,RL1
0dc39c  calls 0x0a4232
0dc3a0  movbs r13,RL4
0dc3a2  movbs r12,RL7
0dc3a4  calls 0x0a4232
0dc3a8  movb RL6,RL4
0dc3aa  LAB_0dc3aa: movbs r12,0xcb7e
0dc3ae  movbs r13,RL6
0dc3b0  calls 0x0a4232
0dc3b4  movbs r13,RL4
0dc3b6  movbz r12,0xc906
0dc3ba  calls 0x0a42b0
0dc3be  movb 0xcc2e,RL4
0dc3c2  movb RL1,0xc1b9
0dc3c6  cmpb RL1,0xcc2e
0dc3ca  jmpr cc_ULE,0x0dc3d2
0dc3cc  movb RL1,0xc1b9
0dc3d0  jmpr cc_UC,0x0dc3d6
0dc3d2  LAB_0dc3d2: movb RL1,0xcc2e
0dc3d6  LAB_0dc3d6: movb RL6,RL1
0dc3d8  cmpb RL7,#0x0
0dc3da  jmpr cc_EQ,0x0dc3e6
0dc3dc  movb RL6,0xcc2e
0dc3e0  movb 0xcc2d,RL6
0dc3e4  jmpr cc_UC,0x0dc3f6
0dc3e6  LAB_0dc3e6: cmpb RL6,0xcc1e
0dc3ea  jmpr cc_NC,0x0dc3ee
0dc3ec  jmpr cc_UC,0x0dc3f2
0dc3ee  LAB_0dc3ee: movb RL6,0xcc1e
0dc3f2  LAB_0dc3f2: movb 0xcc2d,RL6
0dc3f6  LAB_0dc3f6: movbz r6,0xcc2d
0dc3fa  add r8,r6
0dc3fc  movb RL6,0xcc2d
0dc400  cplb RL6
0dc402  movb 0xcd31,RL6
0dc406  shr r8,#0x2
0dc408  mov r7,r8
0dc40a  movb 0xcc1b,RL7
0dc40e  jmpr cc_UC,0x0dc47c
0dc410  LAB_0dc410: movb RL6,0x1d2
0dc414  movb 0xcc26,RL6
0dc418  movb 0xcc25,RL6
0dc41c  movb 0xcc24,RL6
0dc420  movb 0xcc2d,RL6
0dc424  movb 0xcc1b,RL6
0dc428  mov r12,#0x0
0dc42a  LAB_0dc42a: movb RL6,0x1d2
0dc42e  cplb RL6
0dc430  movb [r12+#0xcd2e],RL6
0dc434  cmpi1 r12,#0x3
0dc436  jmpr cc_SLT,0x0dc42a
0dc438  jmpr cc_UC,0x0dc47c
0dc43a  LAB_0dc43a: movbz r8,0x990d
0dc43e  and r8,0xfdbe
0dc442  jmpr cc_EQ,0x0dc46e
0dc444  movb RL6,0xcc1d
0dc448  movb 0xcc26,RL6
0dc44c  movb 0xcc25,RL6
0dc450  movb 0xcc24,RL6
0dc454  movb 0xcc2d,RL6
0dc458  movb 0xcc1b,RL6
0dc45c  mov r12,#0x0
0dc45e  LAB_0dc45e: movb RL6,0xcc1d
0dc462  cplb RL6
0dc464  movb [r12+#0xcd2e],RL6
0dc468  cmpi1 r12,#0x3
0dc46a  jmpr cc_SLT,0x0dc45e
0dc46c  jmpr cc_UC,0x0dc47c
0dc46e  LAB_0dc46e: movb RL6,#0x3
0dc470  movb 0xd0cd,RL6
0dc474  movb 0xd0ce,0xff1c
0dc478  calls 0x0ae094
0dc47c  LAB_0dc47c: mov r6,[r0+]
0dc47e  mov r7,[r0+]
0dc480  mov r8,[r0+]
0dc482  rets
*/
