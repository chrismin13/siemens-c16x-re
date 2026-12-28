// nvm_load_fault_frames @ 0ddade  (616 bytes)

/* restore fault-memory part 2: v_flt_not_complete 0xE1D0[8] (+0x3F8); per stored fault, freeze
   frames by class into 0xE1FA (+0x40C), 0xE212 (+0x424), 0xE22A (+0x43C) for classes 0..2 and
   0xE242 (+0x454) for class 4/5 (6 bytes each); per-fault state byte to 0xE24E (+0x47B);
   0xFD60.2/.3/.4 from +0x47A; OBD freeze-frame buffer 0xE1E0[26] from +0x460; 0xCAF0 from +0x485.
   Reset bit 0xE776.14 -> 0c9024 (all not-complete set). From nvm_app_restore_all (0dcc36) */

void nvm_load_fault_frames(void)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  if ((v_nvm_reset_mask_a & 0x4000) == 0) {
    uVar7 = 0;
    do {
      uVar4 = v_nvm_blk_base + uVar7 * 2;
      *(undefined2 *)((int3)&v_flt_not_complete + (uint3)(uVar7 << 1)) =
           *(undefined2 *)
            ((uint3)(uVar4 + 0x3f8) +
            (uint3)(v_nvm_blk_base_hi + (ushort)CARRY2(uVar7,uVar7) +
                    (ushort)CARRY2(v_nvm_blk_base,uVar7 * 2) + (ushort)(0xfc07 < uVar4)) * 0x10000);
      uVar7 = uVar7 + 1;
    } while (uVar7 < 8);
    uVar7 = 0;
    if (v_flt_count != 0) {
      do {
        bVar2 = obd_simcond_slot((&v_flt_tab)[uVar7 << 5]);
        if (bVar2 < 4) {
          uVar4 = (ushort)bVar2 * 6;
          if (*(char *)((uint3)(v_nvm_blk_base + 0x410 + uVar4) +
                       (uint3)(v_nvm_blk_base_hi + (ushort)(0xfbef < v_nvm_blk_base) +
                              (ushort)CARRY2(v_nvm_blk_base + 0x410,uVar4)) * 0x10000) != '\0') {
            uVar3 = uVar4 + 0xe1fa;
            uVar5 = v_nvm_blk_base + 0x40c + uVar4;
            uVar6 = v_nvm_blk_base_hi + (ushort)(0xfbf3 < v_nvm_blk_base) +
                    (ushort)CARRY2(v_nvm_blk_base + 0x40c,uVar4);
            bVar2 = 0;
            do {
              *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                   *(undefined1 *)((uint3)uVar5 + (uint3)uVar6 * 0x10000);
              uVar3 = uVar3 + 1;
              bVar1 = 0xfffe < uVar5;
              uVar5 = uVar5 + 1;
              uVar6 = uVar6 + bVar1;
              bVar2 = bVar2 + 1;
            } while (bVar2 < 6);
          }
          if (*(char *)((uint3)(v_nvm_blk_base + 0x428 + uVar4) +
                       (uint3)(v_nvm_blk_base_hi + (ushort)(0xfbd7 < v_nvm_blk_base) +
                              (ushort)CARRY2(v_nvm_blk_base + 0x428,uVar4)) * 0x10000) != '\0') {
            uVar3 = uVar4 + 0xe212;
            uVar5 = v_nvm_blk_base + 0x424 + uVar4;
            uVar6 = v_nvm_blk_base_hi + (ushort)(0xfbdb < v_nvm_blk_base) +
                    (ushort)CARRY2(v_nvm_blk_base + 0x424,uVar4);
            bVar2 = 0;
            do {
              *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                   *(undefined1 *)((uint3)uVar5 + (uint3)uVar6 * 0x10000);
              uVar3 = uVar3 + 1;
              bVar1 = 0xfffe < uVar5;
              uVar5 = uVar5 + 1;
              uVar6 = uVar6 + bVar1;
              bVar2 = bVar2 + 1;
            } while (bVar2 < 6);
          }
          if (*(char *)((uint3)(v_nvm_blk_base + 0x440 + uVar4) +
                       (uint3)(v_nvm_blk_base_hi + (ushort)(0xfbbf < v_nvm_blk_base) +
                              (ushort)CARRY2(v_nvm_blk_base + 0x440,uVar4)) * 0x10000) != '\0') {
            uVar3 = uVar4 + 0xe22a;
            uVar5 = v_nvm_blk_base + 0x43c + uVar4;
            uVar4 = v_nvm_blk_base_hi + (ushort)(0xfbc3 < v_nvm_blk_base) +
                    (ushort)CARRY2(v_nvm_blk_base + 0x43c,uVar4);
            bVar2 = 0;
            do {
              *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                   *(undefined1 *)((uint3)uVar5 + (uint3)uVar4 * 0x10000);
              uVar3 = uVar3 + 1;
              bVar1 = 0xfffe < uVar5;
              uVar5 = uVar5 + 1;
              uVar4 = uVar4 + bVar1;
              bVar2 = bVar2 + 1;
            } while (bVar2 < 6);
          }
        }
        else if ((bVar2 < 6) &&
                (uVar4 = (ushort)(byte)(bVar2 - 4) * 6,
                *(char *)((uint3)(v_nvm_blk_base + 0x458 + uVar4) +
                         (uint3)(v_nvm_blk_base_hi + (ushort)(0xfba7 < v_nvm_blk_base) +
                                (ushort)CARRY2(v_nvm_blk_base + 0x458,uVar4)) * 0x10000) != '\0')) {
          uVar3 = uVar4 + 0xe242;
          uVar5 = v_nvm_blk_base + 0x454 + uVar4;
          uVar4 = v_nvm_blk_base_hi + (ushort)(0xfbab < v_nvm_blk_base) +
                  (ushort)CARRY2(v_nvm_blk_base + 0x454,uVar4);
          bVar2 = 0;
          do {
            *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                 *(undefined1 *)((uint3)uVar5 + (uint3)uVar4 * 0x10000);
            uVar3 = uVar3 + 1;
            bVar1 = 0xfffe < uVar5;
            uVar5 = uVar5 + 1;
            uVar4 = uVar4 + bVar1;
            bVar2 = bVar2 + 1;
          } while (bVar2 < 6);
        }
        uVar7 = uVar7 + 1;
      } while (uVar7 < v_flt_count);
    }
    uVar7 = 0;
    if (v_flt_count != 0) {
      do {
        (&v_flt_id_state)[(uint3)(byte)(&v_flt_tab)[uVar7 << 5] * 2] =
             *(undefined1 *)
              ((uint3)(v_nvm_blk_base + 0x47b + uVar7) +
              (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb84 < v_nvm_blk_base) +
                     (ushort)CARRY2(v_nvm_blk_base + 0x47b,uVar7)) * 0x10000);
        uVar7 = uVar7 + 1;
      } while (uVar7 < v_flt_count);
    }
    uVar7 = v_nvm_blk_base + 0x47a;
    uVar4 = v_nvm_blk_base_hi + (ushort)(0xfb85 < v_nvm_blk_base);
    bVar2 = *(byte *)((uint3)uVar7 + (uint3)uVar4 * 0x10000);
    uVar3 = (*(byte *)((uint3)uVar7 + (uint3)uVar4 * 0x10000) & 2) >> 1;
    v_obd_dc_flags =
         v_obd_dc_flags & 0xffe3 | (bVar2 & 1) << 2 | uVar3 << 3 |
         ((*(byte *)((uint3)uVar7 + (uint3)uVar4 * 0x10000) & 4) >> 2) << 4;
    if ((uVar3 != 0) || ((bVar2 & 1) != 0)) {
      uVar4 = 0xe1e0;
      uVar7 = v_nvm_blk_base + 0x460;
      uVar3 = v_nvm_blk_base_hi + (ushort)(0xfb9f < v_nvm_blk_base);
      bVar2 = 0;
      do {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)uVar7 + (uint3)uVar3 * 0x10000);
        uVar4 = uVar4 + 1;
        bVar1 = 0xfffe < uVar7;
        uVar7 = uVar7 + 1;
        uVar3 = uVar3 + bVar1;
        bVar2 = bVar2 + 1;
      } while (bVar2 < 0x1a);
    }
    v_obd_dc_count =
         *(undefined1 *)
          ((uint3)(v_nvm_blk_base + 0x485) +
          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb7a < v_nvm_blk_base)) * 0x10000);
  }
  else {
    obd_not_complete_set_all();
  }
  return;
}


/* ---- disassembly ----
0ddade  mov [-r0],r6
0ddae0  mov r12,0xe776
0ddae4  jnb r12.0xe,0x0ddaec
0ddae8  jmpa cc_UC,0x0ddd3e
0ddaec  LAB_0ddaec: mov r15,#0x0
0ddaee  LAB_0ddaee: mov r6,r15
0ddaf0  mov r12,#0x0
0ddaf2  add r6,r6
0ddaf4  addc r12,r12
0ddaf6  mov r13,0xe76e
0ddafa  mov r14,0xe770
0ddafe  add r13,r6
0ddb00  addc r14,r12
0ddb02  add r13,#0x3f8
0ddb06  addc r14,#0x0
0ddb08  exts r14, #0x1
0ddb0a  mov r6,[r13]
0ddb0c  mov r12,r15
0ddb0e  shl r12,#0x1
0ddb10  mov [r12+#0xe1d0],r6
0ddb14  add r15,#0x1
0ddb16  cmp r15,#0x8
0ddb1a  jmpr cc_C,0x0ddaee
0ddb1c  mov r15,#0x0
0ddb1e  movbz r6,0xc81a
0ddb22  cmp r6,#0x0
0ddb24  jmpa cc_ULE,0x0ddc90
0ddb28  LAB_0ddb28: mov [-r0],r15
0ddb2a  shl r15,#0x5
0ddb2c  movb RL1,[r15+#0xd1fa]
0ddb30  movbz r12,RL1
0ddb32  calls 0x0c8e24
0ddb36  movb RL6,RL4
0ddb38  mov r15,[r0+]
0ddb3a  cmpb RL6,#0x4
0ddb3c  jmpa cc_NC,0x0ddc26
0ddb40  mov r12,0xe76e
0ddb44  mov r13,0xe770
0ddb48  add r12,#0x410
0ddb4c  addc r13,#0x0
0ddb4e  movbz r6,RL6
0ddb50  mov r10,r6
0ddb52  shl r10,#0x2
0ddb54  sub r10,r6
0ddb56  shl r10,#0x1
0ddb58  mov r2,r10
0ddb5a  mov r3,r2
0ddb5c  ashr r3,#0xf
0ddb5e  add r12,r2
0ddb60  addc r13,r3
0ddb62  exts r13, #0x1
0ddb64  movb RL6,[r12]
0ddb66  jmpr cc_EQ,0x0ddb96
0ddb68  mov r12,#0xe1fa
0ddb6c  add r12,r10
0ddb6e  mov r13,0xe76e
0ddb72  mov r14,0xe770
0ddb76  add r13,#0x40c
0ddb7a  addc r14,#0x0
0ddb7c  add r13,r2
0ddb7e  addc r14,r3
0ddb80  movb RL1,#0x0
0ddb82  LAB_0ddb82: exts r14, #0x1
0ddb84  movb RL6,[r13]
0ddb86  movb [r12],RL6
0ddb88  add r12,#0x1
0ddb8a  add r13,#0x1
0ddb8c  addc r14,#0x0
0ddb8e  addb RL1,#0x1
0ddb90  movbz r6,RL1
0ddb92  cmp r6,#0x6
0ddb94  jmpr cc_C,0x0ddb82
0ddb96  LAB_0ddb96: mov r6,0xe76e
0ddb9a  mov r12,0xe770
0ddb9e  add r6,#0x428
0ddba2  addc r12,#0x0
0ddba4  add r6,r2
0ddba6  addc r12,r3
0ddba8  exts r12, #0x1
0ddbaa  movb RL6,[r6]
0ddbac  jmpr cc_EQ,0x0ddbdc
0ddbae  mov r12,#0xe212
0ddbb2  add r12,r10
0ddbb4  mov r13,0xe76e
0ddbb8  mov r14,0xe770
0ddbbc  add r13,#0x424
0ddbc0  addc r14,#0x0
0ddbc2  add r13,r2
0ddbc4  addc r14,r3
0ddbc6  movb RL1,#0x0
0ddbc8  LAB_0ddbc8: exts r14, #0x1
0ddbca  movb RL6,[r13]
0ddbcc  movb [r12],RL6
0ddbce  add r12,#0x1
0ddbd0  add r13,#0x1
0ddbd2  addc r14,#0x0
0ddbd4  addb RL1,#0x1
0ddbd6  movbz r6,RL1
0ddbd8  cmp r6,#0x6
0ddbda  jmpr cc_C,0x0ddbc8
0ddbdc  LAB_0ddbdc: mov r6,0xe76e
0ddbe0  mov r12,0xe770
0ddbe4  add r6,#0x440
0ddbe8  addc r12,#0x0
0ddbea  add r6,r2
0ddbec  addc r12,r3
0ddbee  exts r12, #0x1
0ddbf0  movb RL6,[r6]
0ddbf2  jmpa cc_EQ,0x0ddc84
0ddbf6  mov r12,#0xe22a
0ddbfa  add r12,r10
0ddbfc  mov r13,0xe76e
0ddc00  mov r14,0xe770
0ddc04  add r13,#0x43c
0ddc08  addc r14,#0x0
0ddc0a  add r13,r2
0ddc0c  addc r14,r3
0ddc0e  movb RL1,#0x0
0ddc10  LAB_0ddc10: exts r14, #0x1
0ddc12  movb RL6,[r13]
0ddc14  movb [r12],RL6
0ddc16  add r12,#0x1
0ddc18  add r13,#0x1
0ddc1a  addc r14,#0x0
0ddc1c  addb RL1,#0x1
0ddc1e  movbz r6,RL1
0ddc20  cmp r6,#0x6
0ddc22  jmpr cc_C,0x0ddc10
0ddc24  jmpr cc_UC,0x0ddc84
0ddc26  LAB_0ddc26: movbz r12,RL6
0ddc28  cmp r12,#0x6
0ddc2a  jmpr cc_SGE,0x0ddc84
0ddc2c  subb RL6,#0x4
0ddc2e  mov r12,0xe76e
0ddc32  mov r14,0xe770
0ddc36  add r12,#0x458
0ddc3a  addc r14,#0x0
0ddc3c  movbz r6,RL6
0ddc3e  mov r13,r6
0ddc40  shl r13,#0x2
0ddc42  sub r13,r6
0ddc44  shl r13,#0x1
0ddc46  mov r1,r13
0ddc48  mov r2,r1
0ddc4a  ashr r2,#0xf
0ddc4c  add r12,r1
0ddc4e  addc r14,r2
0ddc50  exts r14, #0x1
0ddc52  movb RL6,[r12]
0ddc54  jmpr cc_EQ,0x0ddc84
0ddc56  mov r12,#0xe242
0ddc5a  add r12,r13
0ddc5c  mov r13,0xe76e
0ddc60  mov r14,0xe770
0ddc64  add r13,#0x454
0ddc68  addc r14,#0x0
0ddc6a  add r13,r1
0ddc6c  addc r14,r2
0ddc6e  movb RL1,#0x0
0ddc70  LAB_0ddc70: exts r14, #0x1
0ddc72  movb RL6,[r13]
0ddc74  movb [r12],RL6
0ddc76  add r12,#0x1
0ddc78  add r13,#0x1
0ddc7a  addc r14,#0x0
0ddc7c  addb RL1,#0x1
0ddc7e  movbz r6,RL1
0ddc80  cmp r6,#0x6
0ddc82  jmpr cc_C,0x0ddc70
0ddc84  LAB_0ddc84: add r15,#0x1
0ddc86  movbz r6,0xc81a
0ddc8a  cmp r15,r6
0ddc8c  jmpa cc_C,0x0ddb28
0ddc90  LAB_0ddc90: mov r15,#0x0
0ddc92  movbz r6,0xc81a
0ddc96  cmp r6,#0x0
0ddc98  jmpr cc_ULE,0x0ddcce
0ddc9a  LAB_0ddc9a: mov r6,0xe76e
0ddc9e  mov r12,0xe770
0ddca2  add r6,#0x47b
0ddca6  addc r12,#0x0
0ddca8  mov r13,r15
0ddcaa  mov r14,#0x0
0ddcac  add r6,r13
0ddcae  addc r12,r14
0ddcb0  exts r12, #0x1
0ddcb2  movb RL6,[r6]
0ddcb4  mov r12,r15
0ddcb6  shl r12,#0x5
0ddcb8  movb RL1,[r12+#0xd1fa]
0ddcbc  movbz r12,RL1
0ddcbe  shl r12,#0x1
0ddcc0  movb [r12+#0xe24e],RL6
0ddcc4  add r15,#0x1
0ddcc6  movbz r6,0xc81a
0ddcca  cmp r15,r6
0ddccc  jmpr cc_C,0x0ddc9a
0ddcce  LAB_0ddcce: mov r12,0xe76e
0ddcd2  mov r13,0xe770
0ddcd6  add r12,#0x47a
0ddcda  addc r13,#0x0
0ddcdc  exts r13, #0x1
0ddcde  movb RL6,[r12]
0ddce0  bmov 0xfd60.0x2,r6.0x0
0ddce4  exts r13, #0x1
0ddce6  movb RL6,[r12]
0ddce8  bmov 0xfd60.0x3,r6.0x1
0ddcec  exts r13, #0x1
0ddcee  movb RL6,[r12]
0ddcf0  bmov 0xfd60.0x4,r6.0x2
0ddcf4  jb 0xfd60.0x3,0x0ddcfc
0ddcf8  jnb 0xfd60.0x2,0x0ddd26
0ddcfc  LAB_0ddcfc: mov r12,#0xe1e0
0ddd00  mov r13,0xe76e
0ddd04  mov r14,0xe770
0ddd08  add r13,#0x460
0ddd0c  addc r14,#0x0
0ddd0e  movb RL1,#0x0
0ddd10  LAB_0ddd10: exts r14, #0x1
0ddd12  movb RL6,[r13]
0ddd14  movb [r12],RL6
0ddd16  add r12,#0x1
0ddd18  add r13,#0x1
0ddd1a  addc r14,#0x0
0ddd1c  addb RL1,#0x1
0ddd1e  movbz r6,RL1
0ddd20  cmp r6,#0x1a
0ddd24  jmpr cc_C,0x0ddd10
0ddd26  LAB_0ddd26: mov r6,0xe76e
0ddd2a  mov r12,0xe770
0ddd2e  add r6,#0x485
0ddd32  addc r12,#0x0
0ddd34  exts r12, #0x1
0ddd36  movb RL6,[r6]
0ddd38  movb 0xcaf0,RL6
0ddd3c  jmpr cc_UC,0x0ddd42
0ddd3e  LAB_0ddd3e: calls 0x0c9024
0ddd42  LAB_0ddd42: mov r6,[r0+]
0ddd44  rets
*/
