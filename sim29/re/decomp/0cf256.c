// lam_o2_dn_htr_diag @ 0cf256  (526 bytes)

/* Called by lam_task_1f_ctrl_adapt (0c4a30): downstream O2 heater/internal-resistance diagnostic
   (0xD03A, exh temp 0xD266, map 0x936B2(MAF)), stores 0xC35C, reports DTC 0x7E via 0ae4fc ->
   0xFDF8.3 */

void lam_o2_dn_htr_diag(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  sVar3 = v_lam_bank_ptr;
  if (*(short *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) != 8) {
    uVar6 = v_vid_o2_flags;
    if (((uVar6 & 0x100) == 0) && (uVar6 = v_ign_coil_fault_flags, (uVar6 & 0x400) == 0)) {
      uVar6 = PSW;
      PSW = uVar6 & 0xffbf;
    }
    else {
      uVar6 = PSW;
      PSW = uVar6 | 0x40;
    }
    uVar4 = PSW;
    uVar2 = v_obd_lam_psp_flags;
    uVar6 = v_exh_manif_temp;
    uVar1 = v_eng_state_flags;
    if (((uVar1 & 0x8000) == 0) || ((uVar2 & 8) != 0)) {
      uVar6 = 0;
      *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(sVar3 + 0x1ccU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar3 + 0x1c4U & 0x3fff) + 0xf0000) = 0;
    }
    else {
      uVar1 = v_lam_sw_flags;
      if (((((uVar1 & 0x100) == 0) || (DAT_0f103a != 4)) ||
          (uVar1 = v_sens_pwr_flags, (uVar1 & 4) == 0)) ||
         ((DAT_0f103c < DAT_0f1d9f || (DAT_0f1d9d < DAT_0f103c)))) {
        uVar6 = 0;
        *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 1;
        *(undefined1 *)((uint3)(sVar3 + 0x1ccU & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(sVar3 + 0x1c4U & 0x3fff) + 0xf0000) = 0;
      }
      else if (*(byte *)((uint3)(sVar3 + 0x1ccU & 0x3fff) + 0xf0000) < DAT_0f1e3c) {
        uVar6 = 0;
        *(char *)((uint3)(sVar3 + 0x1ccU & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(sVar3 + 0x1ccU & 0x3fff) + 0xf0000) + '\x01';
        *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 2;
      }
      else if ((uVar4 & 0x40) == 0) {
        if (DAT_0f1fd6 < uVar6) {
          uVar6 = 0;
          *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 4;
          *(undefined2 *)((uint3)(sVar3 + 0x1c4U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar6 = lib_sub_sat_u16(PTR_DAT_0f1fda._0_2_,uVar6);
          *(ushort *)((uint3)(sVar3 + 0x1c0U & 0x3fff) + 0xf0000) = uVar6 >> 4;
          uVar5 = v_air_maf_pi_ref;
          uVar6 = lib_map1d_u8_x16(0x76b2,uVar5);
          uVar5 = lib_mul_u16_shr8_sat
                            (*(undefined2 *)((uint3)(sVar3 + 0x1c0U & 0x3fff) + 0xf0000),
                             (uVar6 & 0xff) << 4);
          uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0x1c4U & 0x3fff) + 0xf0000),uVar5)
          ;
          *(undefined2 *)((uint3)(sVar3 + 0x1c4U & 0x3fff) + 0xf0000) = uVar5;
          if (*(ushort *)((uint3)(sVar3 + 0x1c4U & 0x3fff) + 0xf0000) < DAT_0f19b4) {
            uVar6 = 0;
            *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 5;
          }
          else if (*(short *)((uint3)(sVar3 + 0xe8U & 0x3fff) + 0xf0000) ==
                   *(short *)(sVar3 + 0x1c2)) {
            uVar6 = 0;
            *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 6;
          }
          else {
            uVar6 = 0x10;
            *(undefined2 *)((uint3)((ushort)(sVar3 + 0x1c2) & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar3 + 0xe8U & 0x3fff) + 0xf0000);
            uVar1 = sVar3 + 0x1c6;
            if (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < DAT_0f1f30) {
              *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
                   *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + 1;
            }
            if (DAT_0f1da8 <= *(ushort *)((uint3)(sVar3 + 0xeaU & 0x3fff) + 0xf0000)) {
              uVar6 = 0x11;
              uVar2 = sVar3 + 0x1c8;
              if (*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) < DAT_0f1a52) {
                *(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
                     *(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + 1;
              }
            }
            DAT_00c35c = *(undefined2 *)((uint3)(sVar3 + 0xeaU & 0x3fff) + 0xf0000);
            if (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < DAT_0f1f30) {
              *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 7;
            }
            else {
              *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 8;
              if (*(ushort *)((uint3)(sVar3 + 0x1c8U & 0x3fff) + 0xf0000) < DAT_0f1a52) {
                uVar6 = uVar6 | 0xa0;
              }
              else {
                uVar6 = uVar6 | 0x61;
              }
            }
          }
        }
      }
      else {
        uVar6 = 0;
        *(undefined2 *)((uint3)(sVar3 + 0x1caU & 0x3fff) + 0xf0000) = 3;
        *(undefined1 *)((uint3)(sVar3 + 0x1ccU & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(sVar3 + 0x1c4U & 0x3fff) + 0xf0000) = 0;
      }
    }
    uVar1 = v_lam_flags_a;
    if ((uVar1 & 8) == 0) {
      obd_fault_report_imm(0x7e,uVar6,1);
      uVar5 = DAT_00fdf8;
      uVar1 = PSW;
      uVar6 = DAT_00fdf8;
      DAT_00fdf8 = uVar6 & 0xfff7 | ((uVar1 & 0x40) >> 6) << 3;
    }
  }
  return;
}


/* ---- disassembly ----
0cf256  mov [-r0],r9
0cf258  mov [-r0],r8
0cf25a  mov [-r0],r7
0cf25c  mov [-r0],r6
0cf25e  sub r0,#0x2
0cf260  mov r8,0xd008
0cf264  mov r4,r8
0cf266  add r4,#0x1ca
0cf26a  mov r5,[r4]
0cf26c  cmp r5,#0x8
0cf270  jmpa cc_EQ,0x0cf458
0cf274  mov r6,#0xd03a
0cf278  jb 0xfd88.0x8,0x0cf284
0cf27c  jmpr cc_UC,0x0cf27e
0cf27e  LAB_0cf27e: jb 0xfdf6.0xa,0x0cf284
0cf282  jmpr cc_UC,0x0cf288
0cf284  LAB_0cf284: bset 0xff10.0x6
0cf286  jmpr cc_UC,0x0cf28a
0cf288  LAB_0cf288: bclr 0xff10.0x6
0cf28a  LAB_0cf28a: bmov r9.0x0,0xff10.0x6
0cf28e  bmov r9.0x1,0xfd5e.0x3
0cf292  mov [r0],0xd266
0cf296  jb 0xfd30.0xf,0x0cf29e
0cf29a  jmpa cc_UC,0x0cf430
0cf29e  LAB_0cf29e: jnb r9.0x1,0x0cf2a6
0cf2a2  jmpa cc_UC,0x0cf430
0cf2a6  LAB_0cf2a6: jb 0xfdb2.0x8,0x0cf2ae
0cf2aa  jmpa cc_UC,0x0cf41a
0cf2ae  LAB_0cf2ae: mov r4,[r6]
0cf2b0  cmp r4,#0x4
0cf2b2  jmpa cc_NE,0x0cf41a
0cf2b6  jb 0xfd86.0x2,0x0cf2be
0cf2ba  jmpa cc_UC,0x0cf41a
0cf2be  LAB_0cf2be: mov r1,r6
0cf2c0  add r1,#0x2
0cf2c2  movb RL4,[r1]
0cf2c4  cmpb RL4,0x1d9f
0cf2c8  jmpa cc_C,0x0cf41a
0cf2cc  movb RL4,[r1]
0cf2ce  cmpb RL4,0x1d9d
0cf2d2  jmpa cc_UGT,0x0cf41a
0cf2d6  mov r4,r8
0cf2d8  add r4,#0x1cc
0cf2dc  movb RL5,[r4]
0cf2de  cmpb RL5,0x1e3c
0cf2e2  jmpa cc_C,0x0cf404
0cf2e6  jnb r9.0x0,0x0cf2ee
0cf2ea  jmpa cc_UC,0x0cf3ee
0cf2ee  LAB_0cf2ee: mov r4,[r0]
0cf2f0  cmp r4,0x1fd6
0cf2f4  jmpa cc_UGT,0x0cf3de
0cf2f8  mov r12,0x1fda
0cf2fc  mov r13,r4
0cf2fe  calls 0x09909e
0cf302  shr r4,#0x4
0cf304  mov r5,r8
0cf306  add r5,#0x1c0
0cf30a  mov [r5],r4
0cf30c  mov r12,#0x76b2
0cf310  mov r13,0xd0da
0cf314  calls 0x098116
0cf318  movbz r13,RL4
0cf31a  shl r13,#0x4
0cf31c  mov r12,[r8+#0x1c0]
0cf320  calls 0x098df0
0cf324  mov r13,r4
0cf326  mov r4,r8
0cf328  add r4,#0x1c4
0cf32c  mov r12,[r4]
0cf32e  calls 0x09854e
0cf332  mov r5,r8
0cf334  add r5,#0x1c4
0cf338  mov [r5],r4
0cf33a  mov r4,[r8+#0x1c4]
0cf33e  cmp r4,0x19b4
0cf342  jmpr cc_C,0x0cf3d4
0cf344  mov r1,r8
0cf346  add r1,#0xe8
0cf34a  mov r4,[r1]
0cf34c  mov r2,r8
0cf34e  add r2,#0x1c2
0cf352  cmp r4,[r2]
0cf354  jmpr cc_EQ,0x0cf3ca
0cf356  mov r7,#0x10
0cf35a  mov [r2],[r1]
0cf35c  mov r1,r8
0cf35e  add r1,#0x1c6
0cf362  mov r4,[r1]
0cf364  cmp r4,0x1f30
0cf368  jmpr cc_NC,0x0cf370
0cf36a  mov r4,[r1]
0cf36c  add r4,#0x1
0cf36e  mov [r1],r4
0cf370  LAB_0cf370: mov r2,r8
0cf372  add r2,#0xea
0cf376  mov r4,[r2]
0cf378  cmp r4,0x1da8
0cf37c  jmpr cc_C,0x0cf396
0cf37e  mov r7,#0x11
0cf382  mov r3,r8
0cf384  add r3,#0x1c8
0cf388  mov r4,[r3]
0cf38a  cmp r4,0x1a52
0cf38e  jmpr cc_NC,0x0cf396
0cf390  mov r4,[r3]
0cf392  add r4,#0x1
0cf394  mov [r3],r4
0cf396  LAB_0cf396: mov 0xc35c,[r2]
0cf39a  mov r4,[r1]
0cf39c  cmp r4,0x1f30
0cf3a0  jmpr cc_C,0x0cf3c2
0cf3a2  mov r4,#0x8
0cf3a4  mov [r8+#0x1ca],r4
0cf3a8  or r7,#0x20
0cf3ac  mov r4,[r8+#0x1c8]
0cf3b0  cmp r4,0x1a52
0cf3b4  jmpr cc_C,0x0cf3bc
0cf3b6  or r7,#0x41
0cf3ba  jmpr cc_UC,0x0cf444
0cf3bc  LAB_0cf3bc: or r7,#0x80
0cf3c0  jmpr cc_UC,0x0cf444
0cf3c2  LAB_0cf3c2: mov r4,#0x7
0cf3c4  mov [r8+#0x1ca],r4
0cf3c8  jmpr cc_UC,0x0cf444
0cf3ca  LAB_0cf3ca: mov r7,#0x0
0cf3cc  mov r4,#0x6
0cf3ce  mov [r8+#0x1ca],r4
0cf3d2  jmpr cc_UC,0x0cf444
0cf3d4  LAB_0cf3d4: mov r7,#0x0
0cf3d6  mov r4,#0x5
0cf3d8  mov [r8+#0x1ca],r4
0cf3dc  jmpr cc_UC,0x0cf444
0cf3de  LAB_0cf3de: mov r7,#0x0
0cf3e0  mov r4,#0x4
0cf3e2  mov [r8+#0x1ca],r4
0cf3e6  mov r4,#0x0
0cf3e8  mov [r8+#0x1c4],r4
0cf3ec  jmpr cc_UC,0x0cf444
0cf3ee  LAB_0cf3ee: mov r7,#0x0
0cf3f0  mov r4,#0x3
0cf3f2  mov [r8+#0x1ca],r4
0cf3f6  movb RL4,#0x0
0cf3f8  movb [r8+#0x1cc],RL4
0cf3fc  mov r4,#0x0
0cf3fe  mov [r8+#0x1c4],r4
0cf402  jmpr cc_UC,0x0cf444
0cf404  LAB_0cf404: mov r7,#0x0
0cf406  mov r4,r8
0cf408  add r4,#0x1cc
0cf40c  movb RL5,[r4]
0cf40e  addb RL5,#0x1
0cf410  movb [r4],RL5
0cf412  mov r4,#0x2
0cf414  mov [r8+#0x1ca],r4
0cf418  jmpr cc_UC,0x0cf444
0cf41a  LAB_0cf41a: mov r7,#0x0
0cf41c  mov r4,#0x1
0cf41e  mov [r8+#0x1ca],r4
0cf422  movb RL4,#0x0
0cf424  movb [r8+#0x1cc],RL4
0cf428  mov r4,#0x0
0cf42a  mov [r8+#0x1c4],r4
0cf42e  jmpr cc_UC,0x0cf444
0cf430  LAB_0cf430: mov r7,#0x0
0cf432  mov r4,#0x0
0cf434  mov [r8+#0x1ca],r4
0cf438  movb RL4,#0x0
0cf43a  movb [r8+#0x1cc],RL4
0cf43e  mov r4,#0x0
0cf440  mov [r8+#0x1c4],r4
0cf444  LAB_0cf444: jb 0xfd4a.0x3,0x0cf458
0cf448  mov r12,#0x7e
0cf44c  mov r13,r7
0cf44e  mov r14,#0x1
0cf450  calls 0x0ae4fc
0cf454  bmov 0xfdf8.0x3,0xff10.0x6
0cf458  LAB_0cf458: add r0,#0x2
0cf45a  mov r6,[r0+]
0cf45c  mov r7,[r0+]
0cf45e  mov r8,[r0+]
0cf460  mov r9,[r0+]
0cf462  rets
*/
