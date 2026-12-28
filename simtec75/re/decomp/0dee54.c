// nvm_store_fault_frames @ 0dee54  (824 bytes)

/* write v_flt_not_complete 0xE1D0 (+0x3F8) and, per stored fault, freeze frames by class into
   adaptive +0x40C/+0x424/+0x43C (classes 0..2) and +0x454 (class 4/5), per-fault state byte to
   +0x47B, 0xFD60.2/.3/.4 to +0x47A, OBD freeze-frame buffer 0xE1E0 (+0x460), 0xCAF0 (+0x485), via
   nvm_flash_write (0dfa30). From nvm_store_all (0df7d4) */

void nvm_store_fault_frames(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  byte local_6 [2];
  
  nvm_flash_write(v_nvm_blk_base + 0x3f8,v_nvm_blk_base_hi + (ushort)(0xfc07 < v_nvm_blk_base),
                  0xe1d0,0x10);
  bVar2 = *(byte *)((uint3)(v_nvm_blk_base + 0x236) +
                   (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdc9 < v_nvm_blk_base)) * 0x10000);
  bVar4 = 0;
  if (bVar2 != 0) {
    do {
      bVar3 = obd_simcond_slot(*(undefined1 *)
                                ((uint3)(v_nvm_blk_base + 0x238 + (ushort)bVar4 * 0x20) +
                                (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdc7 < v_nvm_blk_base) +
                                       (ushort)CARRY2(v_nvm_blk_base + 0x238,(ushort)bVar4 * 0x20))
                                * 0x10000));
      if (bVar3 < 4) {
        uVar6 = (ushort)bVar3 * 6;
        if (*(char *)((uint3)uVar6 + 0xe1fe) == '\0') {
          uVar5 = uVar6 + 0xe1fa;
          v_nvm_prev_counter = 0;
          DAT_00f688 = 0;
          do {
            *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 0;
            uVar5 = uVar5 + 1;
            bVar1 = v_nvm_prev_counter != 0xffff;
            v_nvm_prev_counter = v_nvm_prev_counter + 1;
            DAT_00f688 = (DAT_00f688 + 1) - (ushort)bVar1;
          } while (DAT_00f688 == 0 && v_nvm_prev_counter < 6);
        }
        nvm_flash_write(v_nvm_blk_base + 0x40c + uVar6,
                        v_nvm_blk_base_hi + (ushort)(0xfbf3 < v_nvm_blk_base) +
                        (ushort)CARRY2(v_nvm_blk_base + 0x40c,uVar6),uVar6 + 0xe1fa,6);
        uVar6 = (ushort)bVar3 * 6;
        if (*(char *)((uint3)uVar6 + 0xe216) == '\0') {
          uVar5 = uVar6 + 0xe212;
          v_nvm_prev_counter = 0;
          DAT_00f688 = 0;
          do {
            *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 0;
            uVar5 = uVar5 + 1;
            bVar1 = v_nvm_prev_counter != 0xffff;
            v_nvm_prev_counter = v_nvm_prev_counter + 1;
            DAT_00f688 = (DAT_00f688 + 1) - (ushort)bVar1;
          } while (DAT_00f688 == 0 && v_nvm_prev_counter < 6);
        }
        nvm_flash_write(v_nvm_blk_base + 0x424 + uVar6,
                        v_nvm_blk_base_hi + (ushort)(0xfbdb < v_nvm_blk_base) +
                        (ushort)CARRY2(v_nvm_blk_base + 0x424,uVar6),uVar6 + 0xe212,6);
        uVar6 = (ushort)bVar3 * 6;
        if (*(char *)((uint3)uVar6 + 0xe22e) == '\0') {
          uVar5 = uVar6 + 0xe22a;
          v_nvm_prev_counter = 0;
          DAT_00f688 = 0;
          do {
            *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 0;
            uVar5 = uVar5 + 1;
            bVar1 = v_nvm_prev_counter != 0xffff;
            v_nvm_prev_counter = v_nvm_prev_counter + 1;
            DAT_00f688 = (DAT_00f688 + 1) - (ushort)bVar1;
          } while (DAT_00f688 == 0 && v_nvm_prev_counter < 6);
        }
        nvm_flash_write(v_nvm_blk_base + 0x43c + uVar6,
                        v_nvm_blk_base_hi + (ushort)(0xfbc3 < v_nvm_blk_base) +
                        (ushort)CARRY2(v_nvm_blk_base + 0x43c,uVar6),uVar6 + 0xe22a,6);
      }
      else if (bVar3 < 6) {
        uVar6 = (ushort)(byte)(bVar3 - 4) * 6;
        if ((&DAT_00e246)[uVar6] == '\0') {
          uVar5 = uVar6 + 0xe242;
          v_nvm_prev_counter = 0;
          DAT_00f688 = 0;
          do {
            *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 0;
            uVar5 = uVar5 + 1;
            bVar1 = v_nvm_prev_counter != 0xffff;
            v_nvm_prev_counter = v_nvm_prev_counter + 1;
            DAT_00f688 = (DAT_00f688 + 1) - (ushort)bVar1;
          } while (DAT_00f688 == 0 && v_nvm_prev_counter < 6);
        }
        nvm_flash_write(v_nvm_blk_base + 0x454 + uVar6,
                        v_nvm_blk_base_hi + (ushort)(0xfbab < v_nvm_blk_base) +
                        (ushort)CARRY2(v_nvm_blk_base + 0x454,uVar6),uVar6 + 0xe242,6);
      }
      bVar4 = bVar4 + 1;
    } while (bVar4 < bVar2);
  }
  local_6[0] = 0;
  if ((((v_obd_dc_flags & 8) != 0) || ((v_obd_dc_flags & 4) != 0)) && (bVar4 = 0, bVar2 != 0)) {
    do {
      if (*(char *)((uint3)(v_nvm_blk_base + 0x238 + (ushort)bVar4 * 0x20) +
                   (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdc7 < v_nvm_blk_base) +
                          (ushort)CARRY2(v_nvm_blk_base + 0x238,(ushort)bVar4 * 0x20)) * 0x10000) ==
          DAT_00e1e2) {
        if ((v_obd_dc_flags & 8) != 0) {
          local_6[0] = local_6[0] | 2;
        }
        if ((v_obd_dc_flags & 4) != 0) {
          local_6[0] = local_6[0] | 1;
        }
      }
      bVar4 = bVar4 + 1;
    } while (bVar4 < bVar2);
  }
  if (local_6[0] == 0) {
    uVar6 = 0xe1e0;
    bVar4 = 0;
    do {
      *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x70000) = 0;
      uVar6 = uVar6 + 1;
      bVar4 = bVar4 + 1;
    } while (bVar4 < 0x1a);
  }
  nvm_flash_write(v_nvm_blk_base + 0x460,v_nvm_blk_base_hi + (ushort)(0xfb9f < v_nvm_blk_base),
                  0xe1e0,0x1a);
  nvm_flash_write(v_nvm_blk_base + 0x47a,v_nvm_blk_base_hi + (ushort)(0xfb85 < v_nvm_blk_base),
                  local_6,1);
  bVar4 = 0;
  if (bVar2 != 0) {
    do {
      nvm_flash_write(v_nvm_blk_base + 0x47b + (ushort)bVar4,
                      v_nvm_blk_base_hi + (ushort)(0xfb84 < v_nvm_blk_base) +
                      (ushort)CARRY2(v_nvm_blk_base + 0x47b,(ushort)bVar4),
                      (ushort)*(byte *)((uint3)(v_nvm_blk_base + 0x238 + (ushort)bVar4 * 0x20) +
                                       (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdc7 < v_nvm_blk_base)
                                              + (ushort)CARRY2(v_nvm_blk_base + 0x238,
                                                               (ushort)bVar4 * 0x20)) * 0x10000) * 2
                      + -0x1db2,1);
      bVar4 = bVar4 + 1;
    } while (bVar4 < bVar2);
  }
  nvm_flash_write(v_nvm_blk_base + 0x485,v_nvm_blk_base_hi + (ushort)(0xfb7a < v_nvm_blk_base),
                  0xcaf0,1);
  return;
}


/* ---- disassembly ----
0dee54  mov [-r0],r7
0dee56  mov [-r0],r6
0dee58  sub r0,#0x2
0dee5a  mov r12,0xe76e
0dee5e  mov r13,0xe770
0dee62  add r12,#0x3f8
0dee66  addc r13,#0x0
0dee68  mov r14,#0xe1d0
0dee6c  mov r15,#0x10
0dee70  calls 0x0dfa30
0dee74  mov r6,0xe76e
0dee78  mov r12,0xe770
0dee7c  add r6,#0x236
0dee80  addc r12,#0x0
0dee82  exts r12, #0x1
0dee84  movb RL7,[r6]
0dee86  movb RL6,#0x0
0dee88  cmpb RL7,#0x0
0dee8a  jmpa cc_ULE,0x0df074
0dee8e  LAB_0dee8e: mov r12,0xe76e
0dee92  mov r13,0xe770
0dee96  add r12,#0x238
0dee9a  addc r13,#0x0
0dee9c  movbz r14,RL6
0dee9e  shl r14,#0x5
0deea0  mov r15,r14
0deea2  ashr r15,#0xf
0deea4  add r12,r14
0deea6  addc r13,r15
0deea8  exts r13, #0x1
0deeaa  movb RL1,[r12]
0deeac  movbz r12,RL1
0deeae  calls 0x0c8e24
0deeb2  movb [r0],RL4
0deeb4  cmpb RL4,#0x4
0deeb6  jmpa cc_NC,0x0deff8
0deeba  movbz r12,RL4
0deebc  mov r13,r12
0deebe  shl r13,#0x2
0deec0  sub r13,r12
0deec2  shl r13,#0x1
0deec4  movb RL1,[r13+#0xe1fe]
0deec8  jmpr cc_NE,0x0deef4
0deeca  mov r12,#0xe1fa
0deece  add r12,r13
0deed0  mov 0xf686,0xff1c
0deed4  mov 0xf688,0xff1c
0deed8  LAB_0deed8: movb RL1,#0x0
0deeda  movb [r12],RL1
0deedc  add r12,#0x1
0deede  sub 0xf686,0xff1e
0deee2  subc 0xf688,0xff1e
0deee6  mov r14,0xf686
0deeea  mov r15,0xf688
0deeee  sub r14,#0x6
0deef0  subc r15,#0x0
0deef2  jmpr cc_C,0x0deed8
0deef4  LAB_0deef4: mov r14,r13
0deef6  mov r12,0xe76e
0deefa  mov r13,0xe770
0deefe  add r12,#0x40c
0def02  addc r13,#0x0
0def04  mov r15,r13
0def06  mov r13,r14
0def08  mov r1,r13
0def0a  ashr r1,#0xf
0def0c  mov r2,r13
0def0e  mov r13,r15
0def10  add r12,r2
0def12  addc r13,r1
0def14  mov r15,r14
0def16  mov r14,#0xe1fa
0def1a  add r14,r15
0def1c  mov r15,#0x6
0def1e  calls 0x0dfa30
0def22  movb RL1,[r0]
0def24  movbz r12,RL1
0def26  mov r13,r12
0def28  shl r13,#0x2
0def2a  sub r13,r12
0def2c  shl r13,#0x1
0def2e  movb RL2,[r13+#0xe216]
0def32  jmpr cc_NE,0x0def5e
0def34  mov r12,#0xe212
0def38  add r12,r13
0def3a  mov 0xf686,0xff1c
0def3e  mov 0xf688,0xff1c
0def42  LAB_0def42: movb RL1,#0x0
0def44  movb [r12],RL1
0def46  add r12,#0x1
0def48  sub 0xf686,0xff1e
0def4c  subc 0xf688,0xff1e
0def50  mov r14,0xf686
0def54  mov r15,0xf688
0def58  sub r14,#0x6
0def5a  subc r15,#0x0
0def5c  jmpr cc_C,0x0def42
0def5e  LAB_0def5e: mov r14,r13
0def60  mov r12,0xe76e
0def64  mov r13,0xe770
0def68  add r12,#0x424
0def6c  addc r13,#0x0
0def6e  mov r15,r13
0def70  mov r13,r14
0def72  mov r1,r13
0def74  ashr r1,#0xf
0def76  mov r2,r13
0def78  mov r13,r15
0def7a  add r12,r2
0def7c  addc r13,r1
0def7e  mov r15,r14
0def80  mov r14,#0xe212
0def84  add r14,r15
0def86  mov r15,#0x6
0def88  calls 0x0dfa30
0def8c  movb RL1,[r0]
0def8e  movbz r12,RL1
0def90  mov r13,r12
0def92  shl r13,#0x2
0def94  sub r13,r12
0def96  shl r13,#0x1
0def98  movb RL2,[r13+#0xe22e]
0def9c  jmpr cc_NE,0x0defc8
0def9e  mov r12,#0xe22a
0defa2  add r12,r13
0defa4  mov 0xf686,0xff1c
0defa8  mov 0xf688,0xff1c
0defac  LAB_0defac: movb RL1,#0x0
0defae  movb [r12],RL1
0defb0  add r12,#0x1
0defb2  sub 0xf686,0xff1e
0defb6  subc 0xf688,0xff1e
0defba  mov r14,0xf686
0defbe  mov r15,0xf688
0defc2  sub r14,#0x6
0defc4  subc r15,#0x0
0defc6  jmpr cc_C,0x0defac
0defc8  LAB_0defc8: mov r14,r13
0defca  mov r12,0xe76e
0defce  mov r13,0xe770
0defd2  add r12,#0x43c
0defd6  addc r13,#0x0
0defd8  mov r15,r13
0defda  mov r13,r14
0defdc  mov r1,r13
0defde  ashr r1,#0xf
0defe0  mov r2,r13
0defe2  mov r13,r15
0defe4  add r12,r2
0defe6  addc r13,r1
0defe8  mov r15,r14
0defea  mov r14,#0xe22a
0defee  add r14,r15
0deff0  mov r15,#0x6
0deff2  calls 0x0dfa30
0deff6  jmpr cc_UC,0x0df06c
0deff8  LAB_0deff8: movb RL1,[r0]
0deffa  movbz r12,RL1
0deffc  cmp r12,#0x6
0deffe  jmpr cc_SGE,0x0df06c
0df000  subb RL1,#0x4
0df002  movb [r0],RL1
0df004  movbz r12,RL1
0df006  mov r13,r12
0df008  shl r13,#0x2
0df00a  sub r13,r12
0df00c  shl r13,#0x1
0df00e  movb RL2,[r13+#0xe246]
0df012  jmpr cc_NE,0x0df03e
0df014  mov r12,#0xe242
0df018  add r12,r13
0df01a  mov 0xf686,0xff1c
0df01e  mov 0xf688,0xff1c
0df022  LAB_0df022: movb RL1,#0x0
0df024  movb [r12],RL1
0df026  add r12,#0x1
0df028  sub 0xf686,0xff1e
0df02c  subc 0xf688,0xff1e
0df030  mov r14,0xf686
0df034  mov r15,0xf688
0df038  sub r14,#0x6
0df03a  subc r15,#0x0
0df03c  jmpr cc_C,0x0df022
0df03e  LAB_0df03e: mov r14,r13
0df040  mov r12,0xe76e
0df044  mov r13,0xe770
0df048  add r12,#0x454
0df04c  addc r13,#0x0
0df04e  mov r15,r13
0df050  mov r13,r14
0df052  mov r1,r13
0df054  ashr r1,#0xf
0df056  mov r2,r13
0df058  mov r13,r15
0df05a  add r12,r2
0df05c  addc r13,r1
0df05e  mov r15,r14
0df060  mov r14,#0xe242
0df064  add r14,r15
0df066  mov r15,#0x6
0df068  calls 0x0dfa30
0df06c  LAB_0df06c: addb RL6,#0x1
0df06e  cmpb RL6,RL7
0df070  jmpa cc_C,0x0dee8e
0df074  LAB_0df074: movb RL6,#0x0
0df076  movb [r0],RL6
0df078  jb 0xfd60.0x3,0x0df080
0df07c  jnb 0xfd60.0x2,0x0df0c4
0df080  LAB_0df080: movb RL6,#0x0
0df082  cmpb RL7,#0x0
0df084  jmpr cc_ULE,0x0df0c4
0df086  LAB_0df086: mov r12,0xe76e
0df08a  mov r13,0xe770
0df08e  add r12,#0x238
0df092  addc r13,#0x0
0df094  movbz r14,RL6
0df096  shl r14,#0x5
0df098  mov r15,r14
0df09a  ashr r15,#0xf
0df09c  add r12,r14
0df09e  addc r13,r15
0df0a0  exts r13, #0x1
0df0a2  movb RL1,[r12]
0df0a4  cmpb RL1,0xe1e2
0df0a8  jmpr cc_NE,0x0df0be
0df0aa  jnb 0xfd60.0x3,0x0df0b4
0df0ae  movb RL1,[r0]
0df0b0  bset r1.0x1
0df0b2  movb [r0],RL1
0df0b4  LAB_0df0b4: jnb 0xfd60.0x2,0x0df0be
0df0b8  movb RL1,[r0]
0df0ba  bset r1.0x0
0df0bc  movb [r0],RL1
0df0be  LAB_0df0be: addb RL6,#0x1
0df0c0  cmpb RL6,RL7
0df0c2  jmpr cc_C,0x0df086
0df0c4  LAB_0df0c4: movb RL6,[r0]
0df0c6  jmpr cc_EQ,0x0df0d2
0df0c8  jnb 0xfd60.0x4,0x0df0ea
0df0cc  bset r6.0x2
0df0ce  movb [r0],RL6
0df0d0  jmpr cc_UC,0x0df0ea
0df0d2  LAB_0df0d2: mov r12,#0xe1e0
0df0d6  movb RL6,#0x0
0df0d8  LAB_0df0d8: movb RL1,#0x0
0df0da  movb [r12],RL1
0df0dc  add r12,#0x1
0df0de  addb RL6,#0x1
0df0e0  movbz r13,RL6
0df0e2  cmp r13,#0x1a
0df0e6  jmpr cc_C,0x0df0d8
0df0e8  movb [r0],RL1
0df0ea  LAB_0df0ea: mov r12,0xe76e
0df0ee  mov r13,0xe770
0df0f2  add r12,#0x460
0df0f6  addc r13,#0x0
0df0f8  mov r14,#0xe1e0
0df0fc  mov r15,#0x1a
0df100  calls 0x0dfa30
0df104  mov r12,0xe76e
0df108  mov r13,0xe770
0df10c  add r12,#0x47a
0df110  addc r13,#0x0
0df112  mov r14,r0
0df114  mov r15,#0x1
0df116  calls 0x0dfa30
0df11a  movb RL6,#0x0
0df11c  cmpb RL7,#0x0
0df11e  jmpr cc_ULE,0x0df16c
0df120  LAB_0df120: mov r12,0xe76e
0df124  mov r13,0xe770
0df128  add r12,#0x47b
0df12c  addc r13,#0x0
0df12e  movbz r14,RL6
0df130  mov r15,#0x0
0df132  add r12,r14
0df134  addc r13,r15
0df136  mov r14,0xe76e
0df13a  mov r1,0xe770
0df13e  add r14,#0x238
0df142  addc r1,#0x0
0df144  movbz r2,RL6
0df146  shl r2,#0x5
0df148  mov r3,r2
0df14a  ashr r3,#0xf
0df14c  add r14,r2
0df14e  addc r1,r3
0df150  exts r1, #0x1
0df152  movb RL1,[r14]
0df154  movbz r14,RL1
0df156  shl r14,#0x1
0df158  mov r1,r14
0df15a  mov r14,#0xe24e
0df15e  add r14,r1
0df160  mov r15,#0x1
0df162  calls 0x0dfa30
0df166  addb RL6,#0x1
0df168  cmpb RL6,RL7
0df16a  jmpr cc_C,0x0df120
0df16c  LAB_0df16c: mov r12,0xe76e
0df170  mov r13,0xe770
0df174  add r12,#0x485
0df178  addc r13,#0x0
0df17a  mov r14,#0xcaf0
0df17e  mov r15,#0x1
0df180  calls 0x0dfa30
0df184  add r0,#0x2
0df186  mov r6,[r0+]
0df188  mov r7,[r0+]
0df18a  rets
*/
