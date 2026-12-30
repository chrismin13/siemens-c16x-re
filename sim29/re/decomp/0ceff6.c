// lam_o2_up_htr_diag @ 0ceff6  (474 bytes)

/* Called by lam_task_1e_diag_trim (0c49ce): upstream O2 heater/internal-resistance diagnostic
   ([bank+0x10C] vs 0xF1DA6 weighted by 0x936AA(MAF) & exh temp 0xD260), stores 0xC35A, reports DTC
   0x7D via 0ae4fc -> 0xFDF8.2 */

void lam_o2_up_htr_diag(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  sVar4 = v_lam_bank_ptr;
  uVar1 = sVar4 + 0x1da;
  if (*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != 8) {
    uVar6 = v_eng_state_flags;
    if (((uVar6 & 0x8000) == 0) || (uVar6 = v_obd_lam_psp_flags, (uVar6 & 4) != 0)) {
      uVar6 = 0;
      *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(sVar4 + 0x1d8U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar4 + 0x1d0U & 0x3fff) + 0xf0000) = 0;
    }
    else {
      uVar6 = v_lam_o2_flags;
      if (((((uVar6 & 1) == 0) || (*(short *)((uint3)(sVar4 + 0x12aU & 0x3fff) + 0xf0000) != 4)) ||
          (uVar6 = v_sens_pwr_flags, (uVar6 & 4) == 0)) ||
         ((*(byte *)((uint3)(sVar4 + 300U & 0x3fff) + 0xf0000) < DAT_0f1d9e ||
          (DAT_0f1d9c < *(byte *)((uint3)(sVar4 + 300U & 0x3fff) + 0xf0000))))) {
        uVar6 = 0;
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 1;
        *(undefined1 *)((uint3)(sVar4 + 0x1d8U & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(sVar4 + 0x1d0U & 0x3fff) + 0xf0000) = 0;
      }
      else {
        uVar2 = sVar4 + 0x1d8;
        if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) < DAT_0f1e3b) {
          uVar6 = 0;
          *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + '\x01';
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 2;
        }
        else {
          uVar6 = v_lam_flags_a;
          if ((((uVar6 & 8) == 0) && (uVar6 = v_vid_o2_flags, (uVar6 & 0x4000) == 0)) &&
             (uVar6 = v_ign_coil_fault_flags, (uVar6 & 0x200) == 0)) {
            uVar6 = v_cat_temp_model;
            if (DAT_0f1fd4 < uVar6) {
              uVar6 = 0;
              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 4;
              *(undefined2 *)((uint3)(sVar4 + 0x1d0U & 0x3fff) + 0xf0000) = 0;
            }
            else {
              uVar6 = lib_sub_sat_u16(DAT_0f1fd8,uVar6);
              *(ushort *)((uint3)(sVar4 + 0x1d6U & 0x3fff) + 0xf0000) = uVar6 >> 4;
              uVar5 = v_air_maf_pi_ref;
              uVar6 = lib_map1d_u8_x16(0x76aa,uVar5);
              uVar5 = lib_mul_u16_shr8_sat
                                (*(undefined2 *)((uint3)(sVar4 + 0x1d6U & 0x3fff) + 0xf0000),
                                 (uVar6 & 0xff) << 4);
              uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0x1d0U & 0x3fff) + 0xf0000),
                                      uVar5);
              *(undefined2 *)((uint3)(sVar4 + 0x1d0U & 0x3fff) + 0xf0000) = uVar5;
              if (*(ushort *)((uint3)(sVar4 + 0x1d0U & 0x3fff) + 0xf0000) < DAT_0f19b2) {
                uVar6 = 0;
                *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 5;
              }
              else if (*(short *)((uint3)(sVar4 + 0x10aU & 0x3fff) + 0xf0000) ==
                       *(short *)(sVar4 + 0x1ce)) {
                uVar6 = 0;
                *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 6;
              }
              else {
                uVar6 = 0x10;
                *(undefined2 *)((uint3)((ushort)(sVar4 + 0x1ce) & 0x3fff) + 0xf0000) =
                     *(undefined2 *)((uint3)(sVar4 + 0x10aU & 0x3fff) + 0xf0000);
                uVar2 = sVar4 + 0x1d2;
                *(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
                     *(short *)((uint3)(uVar2 & 0x3fff) + 0xf0000) + 1;
                if (DAT_0f1da6 <= *(ushort *)((uint3)(sVar4 + 0x10cU & 0x3fff) + 0xf0000)) {
                  uVar6 = 0x11;
                  uVar3 = sVar4 + 0x1d4;
                  if (*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) < DAT_0f1a50) {
                    *(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
                         *(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + 1;
                  }
                }
                DAT_00c35a = *(undefined2 *)((uint3)(sVar4 + 0x10cU & 0x3fff) + 0xf0000);
                if (*(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000) < DAT_0f1f2e) {
                  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 7;
                }
                else {
                  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 8;
                  if (*(ushort *)((uint3)(sVar4 + 0x1d4U & 0x3fff) + 0xf0000) < DAT_0f1a50) {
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
            *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 3;
            *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 0;
            *(undefined2 *)((uint3)(sVar4 + 0x1d0U & 0x3fff) + 0xf0000) = 0;
          }
        }
      }
    }
    uVar1 = v_lam_flags_a;
    if ((uVar1 & 8) == 0) {
      obd_fault_report_imm(0x7d,uVar6,1);
      uVar5 = DAT_00fdf8;
      uVar6 = PSW;
      uVar1 = DAT_00fdf8;
      DAT_00fdf8 = uVar1 & 0xfffb | ((uVar6 & 0x40) >> 6) << 2;
    }
  }
  return;
}


/* ---- disassembly ----
0ceff6  mov [-r0],r9
0ceff8  mov [-r0],r8
0ceffa  mov [-r0],r7
0ceffc  mov [-r0],r6
0ceffe  mov r9,0xd008
0cf002  mov r6,r9
0cf004  add r6,#0x1da
0cf008  mov r4,[r6]
0cf00a  cmp r4,#0x8
0cf00e  jmpa cc_EQ,0x0cf1c6
0cf012  jb 0xfd30.0xf,0x0cf01a
0cf016  jmpa cc_UC,0x0cf1a0
0cf01a  LAB_0cf01a: jnb 0xfd5e.0x2,0x0cf022
0cf01e  jmpa cc_UC,0x0cf1a0
0cf022  LAB_0cf022: jb 0xfdb0.0x0,0x0cf02a
0cf026  jmpa cc_UC,0x0cf18c
0cf02a  LAB_0cf02a: mov r4,[r9+#0x12a]
0cf02e  cmp r4,#0x4
0cf030  jmpa cc_NE,0x0cf18c
0cf034  jb 0xfd86.0x2,0x0cf03c
0cf038  jmpa cc_UC,0x0cf18c
0cf03c  LAB_0cf03c: mov r7,r9
0cf03e  add r7,#0x12c
0cf042  movb RL4,[r7]
0cf044  cmpb RL4,0x1d9e
0cf048  jmpa cc_C,0x0cf18c
0cf04c  movb RL4,[r7]
0cf04e  cmpb RL4,0x1d9c
0cf052  jmpa cc_UGT,0x0cf18c
0cf056  mov r7,r9
0cf058  add r7,#0x1d8
0cf05c  movb RL4,[r7]
0cf05e  cmpb RL4,0x1e3b
0cf062  jmpa cc_C,0x0cf17e
0cf066  jnb 0xfd4a.0x3,0x0cf06e
0cf06a  jmpa cc_UC,0x0cf16c
0cf06e  LAB_0cf06e: jnb 0xfd88.0xe,0x0cf076
0cf072  jmpa cc_UC,0x0cf16c
0cf076  LAB_0cf076: jnb 0xfdf6.0x9,0x0cf07e
0cf07a  jmpa cc_UC,0x0cf16c
0cf07e  LAB_0cf07e: mov r4,0xd260
0cf082  cmp r4,0x1fd4
0cf086  jmpr cc_UGT,0x0cf15e
0cf088  mov r12,0x1fd8
0cf08c  mov r13,r4
0cf08e  calls 0x09909e
0cf092  shr r4,#0x4
0cf094  mov r5,r9
0cf096  add r5,#0x1d6
0cf09a  mov [r5],r4
0cf09c  mov r12,#0x76aa
0cf0a0  mov r13,0xd0da
0cf0a4  calls 0x098116
0cf0a8  movbz r13,RL4
0cf0aa  shl r13,#0x4
0cf0ac  mov r12,[r9+#0x1d6]
0cf0b0  calls 0x098df0
0cf0b4  mov r13,r4
0cf0b6  mov r4,r9
0cf0b8  add r4,#0x1d0
0cf0bc  mov r12,[r4]
0cf0be  calls 0x09854e
0cf0c2  mov r5,r9
0cf0c4  add r5,#0x1d0
0cf0c8  mov [r5],r4
0cf0ca  mov r4,[r9+#0x1d0]
0cf0ce  cmp r4,0x19b2
0cf0d2  jmpr cc_C,0x0cf156
0cf0d4  mov r1,r9
0cf0d6  add r1,#0x10a
0cf0da  mov r4,[r1]
0cf0dc  mov r2,r9
0cf0de  add r2,#0x1ce
0cf0e2  cmp r4,[r2]
0cf0e4  jmpr cc_EQ,0x0cf14e
0cf0e6  mov r8,#0x10
0cf0ea  mov [r2],[r1]
0cf0ec  mov r1,r9
0cf0ee  add r1,#0x1d2
0cf0f2  mov r4,[r1]
0cf0f4  add r4,#0x1
0cf0f6  mov [r1],r4
0cf0f8  mov r2,r9
0cf0fa  add r2,#0x10c
0cf0fe  mov r4,[r2]
0cf100  cmp r4,0x1da6
0cf104  jmpr cc_C,0x0cf11e
0cf106  mov r8,#0x11
0cf10a  mov r3,r9
0cf10c  add r3,#0x1d4
0cf110  mov r4,[r3]
0cf112  cmp r4,0x1a50
0cf116  jmpr cc_NC,0x0cf11e
0cf118  mov r4,[r3]
0cf11a  add r4,#0x1
0cf11c  mov [r3],r4
0cf11e  LAB_0cf11e: mov 0xc35a,[r2]
0cf122  mov r4,[r1]
0cf124  cmp r4,0x1f2e
0cf128  jmpr cc_C,0x0cf148
0cf12a  mov r4,#0x8
0cf12c  mov [r6],r4
0cf12e  or r8,#0x20
0cf132  mov r4,[r9+#0x1d4]
0cf136  cmp r4,0x1a50
0cf13a  jmpr cc_C,0x0cf142
0cf13c  or r8,#0x41
0cf140  jmpr cc_UC,0x0cf1b2
0cf142  LAB_0cf142: or r8,#0x80
0cf146  jmpr cc_UC,0x0cf1b2
0cf148  LAB_0cf148: mov r4,#0x7
0cf14a  mov [r6],r4
0cf14c  jmpr cc_UC,0x0cf1b2
0cf14e  LAB_0cf14e: mov r8,#0x0
0cf150  mov r4,#0x6
0cf152  mov [r6],r4
0cf154  jmpr cc_UC,0x0cf1b2
0cf156  LAB_0cf156: mov r8,#0x0
0cf158  mov r4,#0x5
0cf15a  mov [r6],r4
0cf15c  jmpr cc_UC,0x0cf1b2
0cf15e  LAB_0cf15e: mov r8,#0x0
0cf160  mov r4,#0x4
0cf162  mov [r6],r4
0cf164  mov r4,#0x0
0cf166  mov [r9+#0x1d0],r4
0cf16a  jmpr cc_UC,0x0cf1b2
0cf16c  LAB_0cf16c: mov r8,#0x0
0cf16e  mov r4,#0x3
0cf170  mov [r6],r4
0cf172  movb RL4,#0x0
0cf174  movb [r7],RL4
0cf176  mov r4,#0x0
0cf178  mov [r9+#0x1d0],r4
0cf17c  jmpr cc_UC,0x0cf1b2
0cf17e  LAB_0cf17e: mov r8,#0x0
0cf180  movb RL4,[r7]
0cf182  addb RL4,#0x1
0cf184  movb [r7],RL4
0cf186  mov r4,#0x2
0cf188  mov [r6],r4
0cf18a  jmpr cc_UC,0x0cf1b2
0cf18c  LAB_0cf18c: mov r8,#0x0
0cf18e  mov r4,#0x1
0cf190  mov [r6],r4
0cf192  movb RL4,#0x0
0cf194  movb [r9+#0x1d8],RL4
0cf198  mov r4,#0x0
0cf19a  mov [r9+#0x1d0],r4
0cf19e  jmpr cc_UC,0x0cf1b2
0cf1a0  LAB_0cf1a0: mov r8,#0x0
0cf1a2  mov r4,#0x0
0cf1a4  mov [r6],r4
0cf1a6  movb RL4,#0x0
0cf1a8  movb [r9+#0x1d8],RL4
0cf1ac  mov r4,#0x0
0cf1ae  mov [r9+#0x1d0],r4
0cf1b2  LAB_0cf1b2: jb 0xfd4a.0x3,0x0cf1c6
0cf1b6  mov r12,#0x7d
0cf1ba  mov r13,r8
0cf1bc  mov r14,#0x1
0cf1be  calls 0x0ae4fc
0cf1c2  bmov 0xfdf8.0x2,0xff10.0x6
0cf1c6  LAB_0cf1c6: mov r6,[r0+]
0cf1c8  mov r7,[r0+]
0cf1ca  mov r8,[r0+]
0cf1cc  mov r9,[r0+]
0cf1ce  rets
*/
