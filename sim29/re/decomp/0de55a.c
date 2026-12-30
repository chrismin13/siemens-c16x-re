// nvm_flash_blk_write @ 0de55a  (1626 bytes)

/* WARNING: Removing unreachable block (ram,0x0de60c) */
/* writes 2 KB learned-values/DTC flash record into dual 8 KB flash banks (0x004000 / 0x006000, 4
   slots each) with CRC-16 (0dee80), seq++ (0xF728), and alternate-bank erase */

void nvm_flash_blk_write(ushort param_1,ushort param_2,ushort param_3,short param_4)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  ushort uVar7;
  ushort unaff_r8;
  ushort unaff_r9;
  ushort local_1c;
  undefined1 local_1a [2];
  undefined1 auStack_18 [2];
  short local_16;
  ushort local_8;
  
  uVar7 = DAT_00fd90;
  DAT_00fd90 = uVar7 & 0xfbff;
  uVar7 = DAT_00fd90;
  DAT_00fd90 = uVar7 & 0xf7ff;
  uVar7 = DAT_00fd90;
  DAT_00fd90 = uVar7 & 0xdfff;
  uVar7 = DAT_00fd90;
  DAT_00fd90 = uVar7 & 0xefff;
  v_nvm_latest_seq = 0;
  DAT_00f72a = 0;
  DAT_00f72c = 0;
  DAT_00f72e = 0;
  v_nvm_latest_ptr = 0;
  DAT_00f722 = 0;
  local_16 = 0;
  DAT_00f724 = 0;
  DAT_00f726 = 0;
  DAT_00c046 = 0x53;
  if (param_4 == 0x53ac) {
    DAT_00c047 = 0x96;
  }
  else {
    DAT_00c047 = 0xac;
  }
  local_1c = 0;
  local_8 = param_1;
  do {
    *(undefined1 *)((uint3)local_1c + 0xf41d) =
         *(undefined1 *)((uint3)local_8 + (uint3)param_2 * 0x4000);
    local_1c = local_1c + 1;
    local_8 = local_8 + 1;
  } while (local_1c < 6);
  uVar7 = PSW;
  if ((uVar7 & 0x800) == 0) {
    WDTCON = 0x9201;
    __service_watchdog();
    nvm_flash_find_latest();
    uVar7 = DAT_00fd90;
    if ((uVar7 & 0x800) == 0) {
      sVar4 = nvm_slot_find_blank(0xf415,4);
      if (sVar4 == 4) {
        unaff_r8 = 0;
        unaff_r9 = 1;
        uVar7 = DAT_00fd90;
        DAT_00fd90 = uVar7 | 0x800;
      }
      else {
        uVar7 = DAT_00fd90;
        DAT_00fd90 = uVar7 & 0xf7ff;
        uVar7 = DAT_00fd90;
        DAT_00fd90 = uVar7 | 0x1000;
      }
    }
    else {
      uVar7 = v_nvm_latest_ptr;
      if (uVar7 < 0x2000) {
        sVar4 = nvm_slot_find_used(0xf415,4);
        if (sVar4 == 4) {
          unaff_r8 = v_nvm_latest_ptr;
          unaff_r9 = DAT_00f722;
          local_16 = *(short *)((uint3)(unaff_r8 + 0x7f2) + (uint3)unaff_r9 * 0x4000);
          if ((local_16 == 0x3c) || (uVar7 = DAT_00fd90, (uVar7 & 0x8000) != 0)) {
            uVar7 = DAT_00fd90;
            DAT_00fd90 = uVar7 & 0xf7ff;
            uVar7 = DAT_00fd90;
            DAT_00fd90 = uVar7 | 0x2000;
          }
          else {
            sVar4 = nvm_slot_find_blank(0xf419,4);
            if (sVar4 == 4) {
              unaff_r8 = 0x2000;
              unaff_r9 = 1;
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 | 0x800;
            }
            else {
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 & 0xf7ff;
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 | 0x2000;
            }
          }
        }
        else {
          uVar7 = sVar4 * 0x800 + 0x4000;
          unaff_r9 = uVar7 >> 0xe;
          unaff_r8 = uVar7 & 0x3fff;
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 | 0x800;
          if (sVar4 != 0) {
            uVar7 = DAT_00fd90;
            if ((uVar7 & 0x8000) == 0) {
              sVar4 = nvm_slot_find_blank(0xf419,4);
              if (sVar4 != 4) {
                uVar7 = DAT_00fd90;
                DAT_00fd90 = uVar7 | 0x2000;
              }
            }
            else {
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 | 0x2000;
            }
          }
        }
      }
      else {
        sVar4 = nvm_slot_find_used(0xf419,4);
        if (sVar4 == 4) {
          unaff_r8 = v_nvm_latest_ptr;
          unaff_r9 = DAT_00f722;
          local_16 = *(short *)((uint3)(unaff_r8 + 0x7f2) + (uint3)unaff_r9 * 0x4000);
          if ((local_16 == 0x3c) || (uVar7 = DAT_00fd90, (uVar7 & 0x4000) != 0)) {
            uVar7 = DAT_00fd90;
            DAT_00fd90 = uVar7 & 0xf7ff;
            uVar7 = DAT_00fd90;
            DAT_00fd90 = uVar7 | 0x1000;
          }
          else {
            sVar4 = nvm_slot_find_blank(0xf415,4);
            if (sVar4 == 4) {
              unaff_r8 = 0;
              unaff_r9 = 1;
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 | 0x800;
            }
            else {
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 & 0xf7ff;
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 | 0x1000;
            }
          }
        }
        else {
          uVar7 = sVar4 * 0x800 + 0x6000;
          unaff_r9 = uVar7 >> 0xe;
          unaff_r8 = uVar7 & 0x3fff;
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 | 0x800;
          if (sVar4 != 0) {
            uVar7 = DAT_00fd90;
            if ((uVar7 & 0x4000) == 0) {
              sVar4 = nvm_slot_find_blank(0xf415,4);
              if (sVar4 != 4) {
                uVar7 = DAT_00fd90;
                DAT_00fd90 = uVar7 | 0x1000;
              }
            }
            else {
              uVar7 = DAT_00fd90;
              DAT_00fd90 = uVar7 | 0x1000;
            }
          }
        }
      }
    }
    uVar1 = v_nvm_latest_seq;
    sVar4 = DAT_00f72a;
    uVar2 = DAT_00f72c;
    uVar7 = uVar1 - uVar2;
    sVar6 = DAT_00f72e;
    if (((sVar4 - sVar6) - (ushort)(uVar1 < uVar2) != (ushort)(uVar7 < 0x80) || uVar7 != 0x80) &&
        (sVar4 - sVar6 != (ushort)(uVar1 < uVar2) || uVar7 >= 0x80)) {
      uVar5 = DAT_00f72c;
      uVar3 = DAT_00f72e;
      v_nvm_latest_seq = uVar5;
      DAT_00f72a = uVar3;
    }
    sVar4 = v_nvm_latest_seq;
    v_nvm_latest_seq = sVar4 + 1;
    sVar6 = DAT_00f72a;
    DAT_00f72a = (sVar6 + 1) - (ushort)(sVar4 != -1);
    sVar4 = v_nvm_latest_seq;
    sVar6 = DAT_00f72a;
    if (sVar6 + 1U == (ushort)(sVar4 != -1) && sVar4 == -1) {
      v_nvm_latest_seq = 0xfffe;
      DAT_00f72a = 0xffff;
    }
    DAT_00c048 = 0xca;
    DAT_00c049 = 0x35;
    uVar7 = DAT_00fd90;
    if ((uVar7 & 0x800) == 0) {
      if (local_16 != 0) {
        DAT_00c046 = 0x65;
        nvm_flash_prog_call(unaff_r8 + 0x7f2 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_1c,2);
        DAT_00c046 = 0x53;
      }
      uVar7 = DAT_00fd90;
      if ((uVar7 & 0x1000) == 0) {
        uVar7 = DAT_00fd90;
        if ((uVar7 & 0x2000) != 0) {
          nvm_flash_erase_call(0x6000,0);
          nvm_flash_bank_blank_scan(0xf419,0x6000,0,4);
          sVar4 = nvm_slot_find_used(0xf419,4);
          if (sVar4 == 4) {
            uVar7 = DAT_00fd90;
            DAT_00fd90 = uVar7 & 0xf7ff;
          }
          else {
            uVar7 = DAT_00fd90;
            DAT_00fd90 = uVar7 | 0x800;
          }
          uVar7 = sVar4 * 0x800 + 0x6000;
          unaff_r9 = uVar7 >> 0xe;
          unaff_r8 = uVar7 & 0x3fff;
        }
      }
      else {
        nvm_flash_erase_call(0x4000,0);
        nvm_flash_bank_blank_scan(0xf415,0x4000,0,4);
        sVar4 = nvm_slot_find_used(0xf415,4);
        if (sVar4 == 4) {
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 & 0xf7ff;
        }
        else {
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 | 0x800;
        }
        uVar7 = sVar4 * 0x800 + 0x4000;
        unaff_r9 = uVar7 >> 0xe;
        unaff_r8 = uVar7 & 0x3fff;
      }
      uVar7 = DAT_00fd90;
      DAT_00fd90 = uVar7 & 0xdfff;
      uVar7 = DAT_00fd90;
      DAT_00fd90 = uVar7 & 0xefff;
    }
    uVar7 = DAT_00fd90;
    if ((uVar7 & 0x800) != 0) {
      uVar7 = DAT_00fd90;
      DAT_00fd90 = uVar7 & 0xfbff;
      nvm_flash_prog_call(unaff_r8 | unaff_r9 << 0xe,unaff_r9 >> 2,0xf728,4);
      uVar7 = v_nvm_latest_seq;
      sVar4 = DAT_00f72a;
      DAT_00f734 = -0x58ba - uVar7;
      DAT_00f736 = (0x5cb4 - sVar4) - (ushort)(0xa746 < uVar7);
      nvm_flash_prog_call(unaff_r8 + 0x7f8 | unaff_r9 << 0xe,unaff_r9 >> 2,0xf734,4);
      nvm_flash_prog_call(unaff_r8 + 4 | unaff_r9 << 0xe,unaff_r9 >> 2,0xf41d,6);
      v_nvm_latest_ptr = unaff_r8 + 0xc;
      DAT_00f722 = unaff_r9;
      local_1c = 0;
      uVar7 = param_3;
      while (*(short *)((uint3)(uVar7 & 0x3fff) + 0xf0000) != 0) {
        uVar1 = v_nvm_latest_ptr;
        uVar2 = DAT_00f722;
        nvm_flash_prog_call(uVar1 | uVar2 << 0xe,uVar2 >> 2,
                            *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0xf0000),
                            *(undefined2 *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000));
        sVar4 = v_nvm_latest_ptr;
        uVar5 = DAT_00f722;
        v_nvm_latest_ptr = sVar4 + *(short *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000);
        DAT_00f722 = uVar5;
        local_1c = local_1c + *(short *)((uint3)(uVar7 + 4 & 0x3fff) + 0xf0000);
        uVar7 = uVar7 + 6;
      }
      v_nvm_latest_ptr = unaff_r8 + 0x7f4;
      DAT_00f722 = unaff_r9;
      uVar7 = DAT_00fd90;
      if ((uVar7 & 0x400) == 0) {
        nvm_flash_prog_call(unaff_r8 + 10 | unaff_r9 << 0xe,unaff_r9 >> 2,auStack_18,2);
      }
      sVar4 = lib_crc16_arc_far(0,unaff_r8,unaff_r9,local_1c + 0xc);
      uVar5 = lib_crc16_arc_far(0,0x3728,3,4);
      uVar5 = lib_crc16_arc_far(uVar5,0x341d,3,6);
      sVar6 = lib_crc16_arc_far(uVar5,(ushort)auStack_18 & 0x3fff,3,2);
      while (*(short *)((uint3)(param_3 & 0x3fff) + 0xf0000) != 0) {
        uVar7 = *(ushort *)((uint3)(param_3 & 0x3fff) + 0xf0000);
        uVar1 = *(ushort *)((uint3)((uVar7 >> 0xe) << 1) + 0xfe00);
        sVar6 = lib_crc16_arc_far(sVar6,uVar7 & 0x3fff,
                                  uVar1 & 0xfffc |
                                  ((uVar1 & 1) << 0xe | ((uVar1 & 2) >> 1) << 0xf) >> 0xe,
                                  *(undefined2 *)((uint3)(param_3 + 4 & 0x3fff) + 0xf0000));
        param_3 = param_3 + 6;
      }
      if (sVar4 == sVar6) {
        uVar7 = DAT_00fd90;
        DAT_00fd90 = uVar7 | 0x20;
        uVar7 = DAT_00fd90;
        if ((uVar7 & 0x400) == 0) {
          DAT_00f724 = unaff_r8 + 0x7fc | unaff_r9 << 0xe;
          DAT_00f726 = unaff_r9 >> 2;
        }
        else {
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 & 0xffdf;
          DAT_00f724 = 0;
          DAT_00f726 = 0;
        }
      }
      else {
        uVar7 = DAT_00fd90;
        DAT_00fd90 = uVar7 & 0xffdf;
        DAT_00f724 = 0;
        DAT_00f726 = 0;
      }
      nvm_flash_prog_call(unaff_r8 + 0x7fe | unaff_r9 << 0xe,unaff_r9 >> 2,local_1a,2);
      nvm_flash_prog_call(unaff_r8 + 0x7f6 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_1c,2);
      uVar7 = DAT_00fd90;
      if ((uVar7 & 0x2000) == 0) {
        uVar7 = DAT_00fd90;
        if ((uVar7 & 0x1000) != 0) {
          nvm_flash_prog_call(&local_1c,2);
          nvm_flash_erase_call(0x4000,0);
          DAT_00c046 = 0x65;
          nvm_flash_prog_call(unaff_r8 + 0x7f2 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_1c,2);
        }
      }
      else {
        nvm_flash_prog_call(&local_1c,2);
        nvm_flash_erase_call(0x6000,0);
        DAT_00c046 = 0x65;
        nvm_flash_prog_call(unaff_r8 + 0x7f2 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_1c,2);
      }
    }
    WDTCON = 0x9201;
    __service_watchdog();
  }
  DAT_00c046 = 0;
  DAT_00c047 = 0;
  DAT_00c048 = 0;
  DAT_00c049 = 0;
  uVar7 = DAT_00fd90;
  DAT_00fd90 = uVar7 & 0xf7ff;
  uVar7 = DAT_00fd90;
  DAT_00fd90 = uVar7 & 0xefff;
  uVar7 = DAT_00fd90;
  DAT_00fd90 = uVar7 & 0xdfff;
  return;
}


/* ---- disassembly ----
0de55a  mov [-r0],r15
0de55c  mov [-r0],r14
0de55e  mov [-r0],r13
0de560  mov [-r0],r12
0de562  mov [-r0],r9
0de564  mov [-r0],r8
0de566  mov [-r0],r7
0de568  mov [-r0],r6
0de56a  sub r0,#0x4
0de56c  sub r0,#0x8
0de570  bclr 0xfd90.0xa
0de572  bclr 0xfd90.0xb
0de574  bclr 0xfd90.0xd
0de576  bclr 0xfd90.0xc
0de578  mov 0xf728,0xff1c
0de57c  mov 0xf72a,0xff1c
0de580  mov 0xf72c,0xff1c
0de584  mov 0xf72e,0xff1c
0de588  mov r4,#0x0
0de58a  mov r5,#0x0
0de58c  mov 0xf720,r4
0de590  mov 0xf722,r5
0de594  mov r2,#0x0
0de596  mov [r0+#0x6],r2
0de59a  mov r4,#0x0
0de59c  mov r5,#0x0
0de59e  mov 0xf724,r4
0de5a2  mov 0xf726,r5
0de5a6  movb RL4,#0x53
0de5aa  movb 0xc046,RL4
0de5ae  cmp r15,#0x53ac
0de5b2  jmpr cc_NE,0x0de5be
0de5b4  movb RL5,#0x96
0de5b8  movb 0xc047,RL5
0de5bc  jmpr cc_UC,0x0de5c6
0de5be  LAB_0de5be: movb RL4,#0xac
0de5c2  movb 0xc047,RL4
0de5c6  LAB_0de5c6: mov r4,#0x0
0de5c8  mov [r0],r4
0de5ca  LAB_0de5ca: mov r4,[r0+#0x14]
0de5ce  mov r5,[r0+#0x16]
0de5d2  extp r5, #0x1
0de5d4  movb RL3,[r4]
0de5d6  mov r2,[r0]
0de5d8  movb [r2+#0xf41d],RL3
0de5dc  add r2,#0x1
0de5de  mov [r0],r2
0de5e0  add r4,#0x1
0de5e2  mov [r0+#0x14],r4
0de5e6  cmp r2,#0x6
0de5e8  jmpr cc_C,0x0de5ca
0de5ea  jnb 0xff10.0xb,0x0de5f2
0de5ee  jmpa cc_UC,0x0deb8a
0de5f2  LAB_0de5f2: mov 0xffae,#0x9201
0de5f6  srvwdt
0de5fa  calls 0x0df2ba
0de5fe  jb 0xfd90.0xb,0x0de606
0de602  jmpa cc_UC,0x0de728
0de606  LAB_0de606: mov r4,0xf720
0de60a  cmp r4,#0x0
0de60c  jmpr cc_C,0x0de6a4
0de60e  mov r5,0xf720
0de612  cmp r5,#0x2000
0de616  jmpr cc_NC,0x0de6a4
0de618  mov r12,#0xf415
0de61c  mov r13,#0x4
0de61e  calls 0x0deea2
0de622  mov [r0],r4
0de624  cmp r4,#0x4
0de626  jmpr cc_NE,0x0de670
0de628  mov r8,0xf720
0de62c  mov r9,0xf722
0de630  extp r9, #0x2
0de632  mov r5,[r8+#0x7f2]
0de636  nop
0de638  mov [r0+#0x6],r5
0de63c  cmp r5,#0x3c
0de640  jmpr cc_EQ,0x0de646
0de642  jnb 0xfd90.0xf,0x0de64e
0de646  LAB_0de646: bclr 0xfd90.0xb
0de648  bset 0xfd90.0xd
0de64a  jmpa cc_UC,0x0de742
0de64e  LAB_0de64e: mov r12,#0xf419
0de652  mov r13,#0x4
0de654  calls 0x0deed6
0de658  cmp r4,#0x4
0de65a  jmpr cc_NE,0x0de668
0de65c  mov r8,#0x2000
0de660  mov r9,#0x1
0de662  bset 0xfd90.0xb
0de664  jmpa cc_UC,0x0de742
0de668  LAB_0de668: bclr 0xfd90.0xb
0de66a  bset 0xfd90.0xd
0de66c  jmpa cc_UC,0x0de742
0de670  LAB_0de670: mov r4,[r0]
0de672  shl r4,#0xb
0de674  add r4,#0x4000
0de678  mov r8,r4
0de67a  mov r9,r8
0de67c  shr r9,#0xe
0de67e  and r8,#0x3fff
0de682  bset 0xfd90.0xb
0de684  mov r4,[r0]
0de686  cmp r4,#0x1
0de688  jmpr cc_C,0x0de742
0de68a  jnb 0xfd90.0xf,0x0de692
0de68e  bset 0xfd90.0xd
0de690  jmpr cc_UC,0x0de742
0de692  LAB_0de692: mov r12,#0xf419
0de696  mov r13,#0x4
0de698  calls 0x0deed6
0de69c  cmp r4,#0x4
0de69e  jmpr cc_EQ,0x0de742
0de6a0  bset 0xfd90.0xd
0de6a2  jmpr cc_UC,0x0de742
0de6a4  LAB_0de6a4: mov r12,#0xf419
0de6a8  mov r13,#0x4
0de6aa  calls 0x0deea2
0de6ae  mov [r0],r4
0de6b0  cmp r4,#0x4
0de6b2  jmpr cc_NE,0x0de6f4
0de6b4  mov r8,0xf720
0de6b8  mov r9,0xf722
0de6bc  extp r9, #0x2
0de6be  mov r5,[r8+#0x7f2]
0de6c2  nop
0de6c4  mov [r0+#0x6],r5
0de6c8  cmp r5,#0x3c
0de6cc  jmpr cc_EQ,0x0de6d2
0de6ce  jnb 0xfd90.0xe,0x0de6d8
0de6d2  LAB_0de6d2: bclr 0xfd90.0xb
0de6d4  bset 0xfd90.0xc
0de6d6  jmpr cc_UC,0x0de742
0de6d8  LAB_0de6d8: mov r12,#0xf415
0de6dc  mov r13,#0x4
0de6de  calls 0x0deed6
0de6e2  cmp r4,#0x4
0de6e4  jmpr cc_NE,0x0de6ee
0de6e6  mov r8,#0x0
0de6e8  mov r9,#0x1
0de6ea  bset 0xfd90.0xb
0de6ec  jmpr cc_UC,0x0de742
0de6ee  LAB_0de6ee: bclr 0xfd90.0xb
0de6f0  bset 0xfd90.0xc
0de6f2  jmpr cc_UC,0x0de742
0de6f4  LAB_0de6f4: mov r4,[r0]
0de6f6  shl r4,#0xb
0de6f8  add r4,#0x6000
0de6fc  mov r8,r4
0de6fe  mov r9,r8
0de700  shr r9,#0xe
0de702  and r8,#0x3fff
0de706  bset 0xfd90.0xb
0de708  mov r4,[r0]
0de70a  cmp r4,#0x1
0de70c  jmpr cc_C,0x0de742
0de70e  jnb 0xfd90.0xe,0x0de716
0de712  bset 0xfd90.0xc
0de714  jmpr cc_UC,0x0de742
0de716  LAB_0de716: mov r12,#0xf415
0de71a  mov r13,#0x4
0de71c  calls 0x0deed6
0de720  cmp r4,#0x4
0de722  jmpr cc_EQ,0x0de742
0de724  bset 0xfd90.0xc
0de726  jmpr cc_UC,0x0de742
0de728  LAB_0de728: mov r12,#0xf415
0de72c  mov r13,#0x4
0de72e  calls 0x0deed6
0de732  cmp r4,#0x4
0de734  jmpr cc_NE,0x0de73e
0de736  mov r8,#0x0
0de738  mov r9,#0x1
0de73a  bset 0xfd90.0xb
0de73c  jmpr cc_UC,0x0de742
0de73e  LAB_0de73e: bclr 0xfd90.0xb
0de740  bset 0xfd90.0xc
0de742  LAB_0de742: mov r4,0xf728
0de746  mov r5,0xf72a
0de74a  sub r4,0xf72c
0de74e  subc r5,0xf72e
0de752  sub r4,#0x80
0de756  subc r5,#0x0
0de758  jmpr cc_ULE,0x0de76a
0de75a  mov r4,0xf72c
0de75e  mov r5,0xf72e
0de762  mov 0xf728,r4
0de766  mov 0xf72a,r5
0de76a  LAB_0de76a: sub 0xf728,0xff1e
0de76e  subc 0xf72a,0xff1e
0de772  mov r4,0xf728
0de776  mov r5,0xf72a
0de77a  sub r4,#0xffff
0de77e  subc r5,#0xffff
0de782  jmpr cc_NE,0x0de790
0de784  mov r4,#0xfffe
0de788  mov 0xf728,r4
0de78c  mov 0xf72a,0xff1e
0de790  LAB_0de790: movb RL4,#0xca
0de794  movb 0xc048,RL4
0de798  movb RL5,#0x35
0de79c  movb 0xc049,RL5
0de7a0  jb 0xfd90.0xb,0x0de874
0de7a4  mov r4,[r0+#0x6]
0de7a8  cmp r4,#0x0
0de7aa  jmpr cc_EQ,0x0de7e2
0de7ac  movb RL4,#0x65
0de7b0  movb 0xc046,RL4
0de7b4  mov r4,#0x3c
0de7b8  mov [r0],r4
0de7ba  mov r12,r8
0de7bc  mov r13,r9
0de7be  add r12,#0x7f2
0de7c2  mov r4,r12
0de7c4  mov r5,r13
0de7c6  shl r5,#0xe
0de7c8  or r4,r5
0de7ca  mov r5,r13
0de7cc  shr r5,#0x2
0de7ce  mov r12,r4
0de7d0  mov r13,r5
0de7d2  mov r14,r0
0de7d4  mov r15,#0x2
0de7d6  calls 0x0de4ee
0de7da  movb RL4,#0x53
0de7de  movb 0xc046,RL4
0de7e2  LAB_0de7e2: jnb 0xfd90.0xc,0x0de82a
0de7e6  mov r12,#0x4000
0de7ea  mov r13,#0x0
0de7ec  calls 0x0de52e
0de7f0  mov r12,#0xf415
0de7f4  mov r13,#0x4000
0de7f8  mov r14,#0x0
0de7fa  mov r15,#0x4
0de7fc  calls 0x0df3b6
0de800  mov r12,#0xf415
0de804  mov r13,#0x4
0de806  calls 0x0deea2
0de80a  mov [r0],r4
0de80c  cmp r4,#0x4
0de80e  jmpr cc_NE,0x0de814
0de810  bclr 0xfd90.0xb
0de812  jmpr cc_UC,0x0de816
0de814  LAB_0de814: bset 0xfd90.0xb
0de816  LAB_0de816: mov r4,[r0]
0de818  shl r4,#0xb
0de81a  add r4,#0x4000
0de81e  mov r8,r4
0de820  mov r9,r8
0de822  shr r9,#0xe
0de824  and r8,#0x3fff
0de828  jmpr cc_UC,0x0de870
0de82a  LAB_0de82a: jnb 0xfd90.0xd,0x0de870
0de82e  mov r12,#0x6000
0de832  mov r13,#0x0
0de834  calls 0x0de52e
0de838  mov r12,#0xf419
0de83c  mov r13,#0x6000
0de840  mov r14,#0x0
0de842  mov r15,#0x4
0de844  calls 0x0df3b6
0de848  mov r12,#0xf419
0de84c  mov r13,#0x4
0de84e  calls 0x0deea2
0de852  mov [r0],r4
0de854  cmp r4,#0x4
0de856  jmpr cc_NE,0x0de85c
0de858  bclr 0xfd90.0xb
0de85a  jmpr cc_UC,0x0de85e
0de85c  LAB_0de85c: bset 0xfd90.0xb
0de85e  LAB_0de85e: mov r4,[r0]
0de860  shl r4,#0xb
0de862  add r4,#0x6000
0de866  mov r8,r4
0de868  mov r9,r8
0de86a  shr r9,#0xe
0de86c  and r8,#0x3fff
0de870  LAB_0de870: bclr 0xfd90.0xd
0de872  bclr 0xfd90.0xc
0de874  LAB_0de874: jb 0xfd90.0xb,0x0de87c
0de878  jmpa cc_UC,0x0deb82
0de87c  LAB_0de87c: bclr 0xfd90.0xa
0de87e  mov r12,r8
0de880  mov r13,r9
0de882  shl r13,#0xe
0de884  or r12,r13
0de886  mov r13,r9
0de888  shr r13,#0x2
0de88a  mov r14,#0xf728
0de88e  mov r15,#0x4
0de890  calls 0x0de4ee
0de894  mov r4,#0xa746
0de898  mov r5,#0x5cb4
0de89c  sub r4,0xf728
0de8a0  subc r5,0xf72a
0de8a4  mov 0xf734,r4
0de8a8  mov 0xf736,r5
0de8ac  mov r12,r8
0de8ae  mov r13,r9
0de8b0  add r12,#0x7f8
0de8b4  mov r4,r12
0de8b6  mov r5,r13
0de8b8  shl r5,#0xe
0de8ba  or r4,r5
0de8bc  mov r5,r13
0de8be  shr r5,#0x2
0de8c0  mov r12,r4
0de8c2  mov r13,r5
0de8c4  mov r14,#0xf734
0de8c8  mov r15,#0x4
0de8ca  calls 0x0de4ee
0de8ce  mov r12,r8
0de8d0  mov r13,r9
0de8d2  add r12,#0x4
0de8d4  mov r4,r12
0de8d6  mov r5,r13
0de8d8  shl r5,#0xe
0de8da  or r4,r5
0de8dc  mov r5,r13
0de8de  shr r5,#0x2
0de8e0  mov r12,r4
0de8e2  mov r13,r5
0de8e4  mov r14,#0xf41d
0de8e8  mov r15,#0x6
0de8ea  calls 0x0de4ee
0de8ee  mov r4,r8
0de8f0  mov r5,r9
0de8f2  add r4,#0xc
0de8f6  mov 0xf720,r4
0de8fa  mov 0xf722,r5
0de8fe  mov r2,#0x0
0de900  mov [r0],r2
0de902  mov r7,[r0+#0x18]
0de906  jmpr cc_UC,0x0de94e
0de908  LAB_0de908: mov r12,0xf720
0de90c  mov r13,0xf722
0de910  mov r4,r12
0de912  mov r5,r13
0de914  shl r5,#0xe
0de916  or r4,r5
0de918  mov r5,r13
0de91a  shr r5,#0x2
0de91c  mov r12,r4
0de91e  mov r13,r5
0de920  mov r14,[r7]
0de922  mov r4,r7
0de924  add r4,#0x4
0de926  mov r15,[r4]
0de928  calls 0x0de4ee
0de92c  mov r4,[r7+#0x4]
0de930  mov r10,0xf720
0de934  mov r11,0xf722
0de938  add r10,r4
0de93a  mov 0xf720,r10
0de93e  mov 0xf722,r11
0de942  mov r4,[r7+#0x4]
0de946  mov r5,[r0]
0de948  add r5,r4
0de94a  mov [r0],r5
0de94c  add r7,#0x6
0de94e  LAB_0de94e: mov r4,[r7]
0de950  cmp r4,#0x0
0de952  jmpr cc_NE,0x0de908
0de954  mov r4,r8
0de956  mov r5,r9
0de958  add r4,#0x7f4
0de95c  mov 0xf720,r4
0de960  mov 0xf722,r5
0de964  jb 0xfd90.0xa,0x0de994
0de968  mov r2,0xff1c
0de96c  mov [r0+#0x4],r2
0de970  mov r12,r8
0de972  mov r13,r9
0de974  add r12,#0xa
0de978  mov r4,r12
0de97a  mov r5,r13
0de97c  shl r5,#0xe
0de97e  or r4,r5
0de980  mov r5,r13
0de982  shr r5,#0x2
0de984  mov r12,r4
0de986  mov r13,r5
0de988  mov r14,#0x4
0de98a  add r14,r0
0de98c  mov r15,#0x2
0de98e  calls 0x0de4ee
0de992  jmpr cc_UC,0x0de99c
0de994  LAB_0de994: mov r4,#0xffff
0de998  mov [r0+#0x4],r4
0de99c  LAB_0de99c: mov r4,[r0]
0de99e  add r4,#0xc
0de9a2  mov [r0],r4
0de9a4  mov r12,#0x0
0de9a6  mov r13,r8
0de9a8  mov r14,r9
0de9aa  mov r15,r4
0de9ac  calls 0x0dee80
0de9b0  mov [r0+#0x2],r4
0de9b4  mov r6,#0x0
0de9b6  mov r12,r6
0de9b8  mov r13,#0x3728
0de9bc  mov r14,#0x3
0de9c0  mov r15,#0x4
0de9c2  calls 0x0dee80
0de9c6  mov r6,r4
0de9c8  mov r12,r6
0de9ca  mov r13,#0x341d
0de9ce  mov r14,#0x3
0de9d2  mov r15,#0x6
0de9d4  calls 0x0dee80
0de9d8  mov r6,r4
0de9da  mov r12,r6
0de9dc  mov r13,#0x4
0de9de  add r13,r0
0de9e0  and r13,#0x3fff
0de9e4  mov r14,#0x3
0de9e8  mov r15,#0x2
0de9ea  calls 0x0dee80
0de9ee  mov r6,r4
0de9f0  mov r7,[r0+#0x18]
0de9f4  jmpr cc_UC,0x0dea2a
0de9f6  LAB_0de9f6: mov r12,r6
0de9f8  mov r4,[r7]
0de9fa  mov r13,r4
0de9fc  mov r14,r13
0de9fe  shr r14,#0xe
0dea00  shl r14,#0x1
0dea02  mov r14,[r14+#0xfe00]
0dea06  bmov r13.0xe,r14.0x0
0dea0a  bmov r13.0xf,r14.0x1
0dea0e  shr r14,#0x2
0dea10  mov [-r0],r13
0dea12  shr r13,#0xe
0dea14  shl r14,#0x2
0dea16  or r14,r13
0dea18  mov r13,[r0+]
0dea1a  and r13,#0x3fff
0dea1e  mov r15,[r7+#0x4]
0dea22  calls 0x0dee80
0dea26  mov r6,r4
0dea28  add r7,#0x6
0dea2a  LAB_0dea2a: mov r4,[r7]
0dea2c  cmp r4,#0x0
0dea2e  jmpr cc_NE,0x0de9f6
0dea30  mov r4,[r0+#0x2]
0dea34  cmp r4,r6
0dea36  jmpr cc_NE,0x0dea72
0dea38  bset 0xfd90.0x5
0dea3a  jnb 0xfd90.0xa,0x0dea54
0dea3e  cpl r4
0dea40  mov [r0+#0x2],r4
0dea44  bclr 0xfd90.0x5
0dea46  mov r4,#0x0
0dea48  mov r5,#0x0
0dea4a  mov 0xf724,r4
0dea4e  mov 0xf726,r5
0dea52  jmpr cc_UC,0x0dea8a
0dea54  LAB_0dea54: mov r4,r8
0dea56  mov r5,r9
0dea58  add r4,#0x7fc
0dea5c  mov r10,r4
0dea5e  mov r11,r5
0dea60  shl r11,#0xe
0dea62  or r10,r11
0dea64  mov r11,r5
0dea66  shr r11,#0x2
0dea68  mov 0xf724,r10
0dea6c  mov 0xf726,r11
0dea70  jmpr cc_UC,0x0dea8a
0dea72  LAB_0dea72: mov r4,[r0+#0x2]
0dea76  cpl r4
0dea78  mov [r0+#0x2],r4
0dea7c  bclr 0xfd90.0x5
0dea7e  mov r4,#0x0
0dea80  mov r5,#0x0
0dea82  mov 0xf724,r4
0dea86  mov 0xf726,r5
0dea8a  LAB_0dea8a: mov r12,r8
0dea8c  mov r13,r9
0dea8e  add r12,#0x7fe
0dea92  mov r4,r12
0dea94  mov r5,r13
0dea96  shl r5,#0xe
0dea98  or r4,r5
0dea9a  mov r5,r13
0dea9c  shr r5,#0x2
0dea9e  mov r12,r4
0deaa0  mov r13,r5
0deaa2  mov r14,#0x2
0deaa4  add r14,r0
0deaa6  mov r15,#0x2
0deaa8  calls 0x0de4ee
0deaac  mov r12,r8
0deaae  mov r13,r9
0deab0  add r12,#0x7f6
0deab4  mov r4,r12
0deab6  mov r5,r13
0deab8  shl r5,#0xe
0deaba  or r4,r5
0deabc  mov r5,r13
0deabe  shr r5,#0x2
0deac0  mov r12,r4
0deac2  mov r13,r5
0deac4  mov r14,r0
0deac6  mov r15,#0x2
0deac8  calls 0x0de4ee
0deacc  jb 0xfd90.0xd,0x0deb2c
0dead0  jnb 0xfd90.0xc,0x0deb82
0dead4  mov r4,#0x7c3e
0dead8  mov [r0],r4
0deada  mov r12,r8
0deadc  mov r13,r9
0deade  add r12,#0x7f2
0deae2  mov r4,r12
0deae4  mov r5,r13
0deae6  shl r5,#0xe
0deae8  or r4,r5
0deaea  mov r5,r13
0deaec  shr r5,#0x2
0deaee  mov r12,r4
0deaf0  mov r13,r5
0deaf2  mov [r0+#0x8],r12
0deaf6  mov [r0+#0xa],r13
0deafa  mov r14,r0
0deafc  mov r15,#0x2
0deafe  calls 0x0de4ee
0deb02  mov r12,#0x4000
0deb06  mov r13,#0x0
0deb08  calls 0x0de52e
0deb0c  movb RL4,#0x65
0deb10  movb 0xc046,RL4
0deb14  mov r4,#0x383c
0deb18  mov [r0],r4
0deb1a  mov r12,[r0+#0x8]
0deb1e  mov r13,[r0+#0xa]
0deb22  mov r14,r0
0deb24  mov r15,#0x2
0deb26  calls 0x0de4ee
0deb2a  jmpr cc_UC,0x0deb82
0deb2c  LAB_0deb2c: mov r4,#0x7c3e
0deb30  mov [r0],r4
0deb32  mov r12,r8
0deb34  mov r13,r9
0deb36  add r12,#0x7f2
0deb3a  mov r4,r12
0deb3c  mov r5,r13
0deb3e  shl r5,#0xe
0deb40  or r4,r5
0deb42  mov r5,r13
0deb44  shr r5,#0x2
0deb46  mov r12,r4
0deb48  mov r13,r5
0deb4a  mov [r0+#0x8],r12
0deb4e  mov [r0+#0xa],r13
0deb52  mov r14,r0
0deb54  mov r15,#0x2
0deb56  calls 0x0de4ee
0deb5a  mov r12,#0x6000
0deb5e  mov r13,#0x0
0deb60  calls 0x0de52e
0deb64  movb RL4,#0x65
0deb68  movb 0xc046,RL4
0deb6c  mov r4,#0x383c
0deb70  mov [r0],r4
0deb72  mov r12,[r0+#0x8]
0deb76  mov r13,[r0+#0xa]
0deb7a  mov r14,r0
0deb7c  mov r15,#0x2
0deb7e  calls 0x0de4ee
0deb82  LAB_0deb82: mov 0xffae,#0x9201
0deb86  srvwdt
0deb8a  LAB_0deb8a: movb 0xc046,0xff1c
0deb8e  movb 0xc047,0xff1c
0deb92  movb 0xc048,0xff1c
0deb96  movb 0xc049,0xff1c
0deb9a  bclr 0xfd90.0xb
0deb9c  bclr 0xfd90.0xc
0deb9e  bclr 0xfd90.0xd
0deba0  add r0,#0x8
0deba4  add r0,#0x4
0deba6  mov r6,[r0+]
0deba8  mov r7,[r0+]
0debaa  mov r8,[r0+]
0debac  mov r9,[r0+]
0debae  add r0,#0x8
0debb2  rets
*/
