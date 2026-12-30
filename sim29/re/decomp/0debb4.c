// nvm_flash_blk_restore @ 0debb4  (716 bytes)

/* boot restore (via 0cd912): scans both 4-slot flash banks via 0df2ba and copies newest valid 2 KB
   learned-values record into RAM */

void nvm_flash_blk_restore(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  bool bVar6;
  undefined1 local_1e [2];
  ushort local_1c;
  short local_1a;
  ushort local_18;
  ushort local_16;
  ushort local_14;
  ushort local_6;
  
  uVar4 = DAT_00fd90;
  DAT_00fd90 = uVar4 & 0xfff7;
  uVar4 = DAT_00fd90;
  DAT_00fd90 = uVar4 & 0xffbf;
  uVar4 = DAT_00fd90;
  DAT_00fd90 = uVar4 & 0xffef;
  uVar4 = DAT_00fd90;
  DAT_00fd90 = uVar4 & 0xfdff;
  uVar4 = DAT_00fd90;
  DAT_00fd90 = uVar4 & 0xff7f;
  uVar4 = DAT_00fd90;
  DAT_00fd90 = uVar4 & 0xfeff;
  uVar4 = DAT_00fd90;
  DAT_00fd90 = uVar4 & 0xf7ff;
  v_nvm_latest_ptr = 0;
  DAT_00f722 = 0;
  v_nvm_latest_seq = 0;
  DAT_00f72a = 0;
  DAT_00f72c = 0;
  DAT_00f72e = 0;
  DAT_00f724 = 0;
  DAT_00f726 = 0;
  nvm_flash_find_latest();
  sVar2 = nvm_slot_find_blank(0xf419,4);
  if ((sVar2 == 4) && (sVar2 = nvm_slot_find_blank(0xf415,4), sVar2 == 4)) {
    uVar4 = DAT_00fd90;
    DAT_00fd90 = uVar4 | 0x10;
  }
  uVar4 = DAT_00fd90;
  uVar5 = DAT_00fd90;
  DAT_00fd90 = uVar5 & 0xffdf | ((uVar4 & 0x800) >> 0xb) << 5;
  uVar4 = DAT_00fd90;
  if ((uVar4 & 0x800) != 0) {
    local_1a = v_nvm_latest_ptr;
    local_18 = DAT_00f722;
    DAT_00f724 = local_1a + 0x7fcU | local_18 << 0xe;
    DAT_00f726 = local_18 >> 2;
    uVar5 = DAT_00f72c;
    sVar1 = DAT_00f72e;
    uVar4 = v_nvm_latest_seq;
    sVar2 = DAT_00f72a;
    if (sVar1 - sVar2 != (ushort)(uVar5 < uVar4) || uVar5 != uVar4) {
      uVar4 = DAT_00fd90;
      DAT_00fd90 = uVar4 | 0x40;
    }
    local_14 = local_1a + 0xc;
    uVar4 = *(ushort *)((uint3)(param_3 & 0x3fff) + 0xf0000);
    uVar5 = *(ushort *)((uint3)(param_3 + 4 & 0x3fff) + 0xf0000);
    local_1c = param_3;
    for (uVar3 = uVar5; ((uVar4 != 0 || (uVar5 != 0)) && (uVar3 < 0x801)); uVar3 = uVar3 + uVar5) {
      if ((uVar4 == 0) || (uVar5 == 0)) {
        local_14 = local_14 + *(short *)((uint3)(local_1c + 4 & 0x3fff) + 0xf0000);
      }
      else {
        for (local_16 = 0; local_16 < uVar5; local_16 = local_16 + 1) {
          *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)local_14 + (uint3)local_18 * 0x4000);
          uVar4 = uVar4 + 1;
          local_14 = local_14 + 1;
        }
      }
      uVar4 = *(ushort *)((uint3)(local_1c + 6 & 0x3fff) + 0xf0000);
      uVar5 = *(ushort *)((uint3)(local_1c + 10 & 0x3fff) + 0xf0000);
      local_1c = local_1c + 6;
    }
    if (((uVar4 == 0) && (uVar5 == 0)) && (uVar3 < 0x801)) {
      uVar4 = DAT_00fd90;
      DAT_00fd90 = uVar4 | 8;
    }
    v_nvm_latest_ptr = local_1a + 0x7f4;
    DAT_00f722 = local_18;
    uVar4 = 0;
    local_6 = param_1;
    do {
      if (*(char *)((uint3)(local_1a + 4 + uVar4) + (uint3)local_18 * 0x4000) !=
          *(char *)((uint3)local_6 + (uint3)param_2 * 0x4000)) {
        uVar4 = DAT_00fd90;
        DAT_00fd90 = uVar4 | 0x200;
        break;
      }
      uVar4 = uVar4 + 1;
      local_6 = local_6 + 1;
    } while (uVar4 < 6);
  }
  uVar4 = DAT_00fd90;
  if ((uVar4 & 8) != 0) {
    uVar4 = *(ushort *)((uint3)(local_1a + 0x7f4) + (uint3)local_18 * 0x4000);
    DAT_00f414 = 0;
    bVar6 = false;
    uVar5 = 0;
    do {
      if (bVar6) {
        if ((uVar4 & 1 << uVar5) == 0) {
          uVar5 = 0xf;
          DAT_00f414 = 0x6a;
        }
      }
      else if ((uVar4 & 1 << uVar5) == 0) {
        DAT_00f414 = DAT_00f414 + 1;
      }
      else {
        bVar6 = true;
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0x10);
    if ((DAT_00f414 != 0) && (DAT_00f414 < 0x11)) {
      uVar4 = DAT_00fd90;
      DAT_00fd90 = uVar4 | 0x80;
    }
    if (DAT_00f414 < 0x10) {
      DAT_00c046 = 0x65;
      DAT_00c047 = 0xac;
      DAT_00c048 = 0xca;
      DAT_00c049 = 0x35;
      uVar4 = SSCRIC;
      SSCRIC = uVar4 & 0xffbf;
      sVar2 = T1;
      do {
        sVar1 = T1;
      } while ((ushort)(sVar1 - sVar2) < 0x178);
      uVar4 = PSW;
      PSW = uVar4 & 0xf7ff;
      nvm_flash_prog_call(local_1a + 0x7f4U | local_18 << 0xe,local_18 >> 2,local_1e,2);
      uVar4 = SSCRIC;
      SSCRIC = uVar4 & 0xff7f;
      sVar2 = T1;
      CC26 = sVar2 + 0xbb;
      uVar4 = SSCRIC;
      SSCRIC = uVar4 | 0x40;
      uVar4 = PSW;
      PSW = uVar4 | 0x800;
    }
    else {
      uVar4 = DAT_00fd90;
      DAT_00fd90 = uVar4 | 0x100;
    }
  }
  DAT_00c046 = 0;
  DAT_00c047 = 0;
  DAT_00c048 = 0;
  DAT_00c049 = 0;
  return;
}


/* ---- disassembly ----
0debb4  mov [-r0],r14
0debb6  mov [-r0],r13
0debb8  mov [-r0],r12
0debba  mov [-r0],r9
0debbc  mov [-r0],r8
0debbe  mov [-r0],r7
0debc0  mov [-r0],r6
0debc2  sub r0,#0x10
0debc6  bclr 0xfd90.0x3
0debc8  bclr 0xfd90.0x6
0debca  bclr 0xfd90.0x4
0debcc  bclr 0xfd90.0x9
0debce  bclr 0xfd90.0x7
0debd0  bclr 0xfd90.0x8
0debd2  bclr 0xfd90.0xb
0debd4  mov r4,#0x0
0debd6  mov r5,#0x0
0debd8  mov 0xf720,r4
0debdc  mov 0xf722,r5
0debe0  mov 0xf728,0xff1c
0debe4  mov 0xf72a,0xff1c
0debe8  mov 0xf72c,0xff1c
0debec  mov 0xf72e,0xff1c
0debf0  mov r4,#0x0
0debf2  mov r5,#0x0
0debf4  mov 0xf724,r4
0debf8  mov 0xf726,r5
0debfc  calls 0x0df2ba
0dec00  mov r12,#0xf419
0dec04  mov r13,#0x4
0dec06  calls 0x0deed6
0dec0a  cmp r4,#0x4
0dec0c  jmpr cc_NE,0x0dec1e
0dec0e  mov r12,#0xf415
0dec12  mov r13,#0x4
0dec14  calls 0x0deed6
0dec18  cmp r4,#0x4
0dec1a  jmpr cc_NE,0x0dec1e
0dec1c  bset 0xfd90.0x4
0dec1e  LAB_0dec1e: bmov 0xfd90.0x5,0xfd90.0xb
0dec22  jb 0xfd90.0xb,0x0dec2a
0dec26  jmpa cc_UC,0x0ded56
0dec2a  LAB_0dec2a: mov r4,0xf720
0dec2e  mov r5,0xf722
0dec32  mov [r0+#0x4],r4
0dec36  mov [r0+#0x6],r5
0dec3a  add r4,#0x7fc
0dec3e  mov r10,r4
0dec40  mov r11,r5
0dec42  shl r11,#0xe
0dec44  or r10,r11
0dec46  mov r11,r5
0dec48  shr r11,#0x2
0dec4a  mov 0xf724,r10
0dec4e  mov 0xf726,r11
0dec52  mov r4,0xf72c
0dec56  mov r5,0xf72e
0dec5a  sub r4,0xf728
0dec5e  subc r5,0xf72a
0dec62  jmpr cc_EQ,0x0dec66
0dec64  bset 0xfd90.0x6
0dec66  LAB_0dec66: mov r4,[r0+#0x4]
0dec6a  mov r5,[r0+#0x6]
0dec6e  add r4,#0xc
0dec72  mov [r0+#0xa],r4
0dec76  mov [r0+#0xc],r5
0dec7a  mov r2,[r0+#0x1c]
0dec7e  mov [r0+#0x2],r2
0dec82  mov r6,[r2]
0dec84  mov r3,[r2+#0x4]
0dec88  mov r8,r3
0dec8a  mov r7,r3
0dec8c  jmpr cc_UC,0x0decf0
0dec8e  LAB_0dec8e: cmp r6,#0x0
0dec90  jmpr cc_EQ,0x0decc8
0dec92  cmp r7,#0x0
0dec94  jmpr cc_EQ,0x0decc8
0dec96  mov r4,#0x0
0dec98  mov [r0+#0x8],r4
0dec9c  jmpr cc_UC,0x0decbe
0dec9e  LAB_0dec9e: mov r4,[r0+#0xa]
0deca2  mov r5,[r0+#0xc]
0deca6  extp r5, #0x1
0deca8  movb RL3,[r4]
0decaa  movb [r6],RL3
0decac  add r6,#0x1
0decae  add r4,#0x1
0decb0  mov [r0+#0xa],r4
0decb4  mov r2,[r0+#0x8]
0decb8  add r2,#0x1
0decba  mov [r0+#0x8],r2
0decbe  LAB_0decbe: mov r4,[r0+#0x8]
0decc2  cmp r4,r7
0decc4  jmpr cc_C,0x0dec9e
0decc6  jmpr cc_UC,0x0decde
0decc8  LAB_0decc8: mov r4,[r0+#0x2]
0deccc  mov r5,[r4+#0x4]
0decd0  mov r10,[r0+#0xa]
0decd4  mov r11,[r0+#0xc]
0decd8  add r10,r5
0decda  mov [r0+#0xa],r10
0decde  LAB_0decde: mov r4,[r0+#0x2]
0dece2  add r4,#0x6
0dece4  mov [r0+#0x2],r4
0dece8  mov r6,[r4]
0decea  mov r7,[r4+#0x4]
0decee  add r8,r7
0decf0  LAB_0decf0: cmp r6,#0x0
0decf2  jmpr cc_NE,0x0decf8
0decf4  cmp r7,#0x0
0decf6  jmpr cc_EQ,0x0decfe
0decf8  LAB_0decf8: cmp r8,#0x801
0decfc  jmpr cc_C,0x0dec8e
0decfe  LAB_0decfe: cmp r6,#0x0
0ded00  jmpr cc_NE,0x0ded0e
0ded02  cmp r7,#0x0
0ded04  jmpr cc_NE,0x0ded0e
0ded06  cmp r8,#0x801
0ded0a  jmpr cc_NC,0x0ded0e
0ded0c  bset 0xfd90.0x3
0ded0e  LAB_0ded0e: mov r4,[r0+#0x4]
0ded12  mov r5,[r0+#0x6]
0ded16  add r4,#0x7f4
0ded1a  mov 0xf720,r4
0ded1e  mov 0xf722,r5
0ded22  mov r8,#0x0
0ded24  LAB_0ded24: mov r4,[r0+#0x4]
0ded28  mov r5,[r0+#0x6]
0ded2c  add r4,#0x4
0ded2e  add r4,r8
0ded30  extp r5, #0x1
0ded32  movb RL3,[r4]
0ded34  mov r4,[r0+#0x18]
0ded38  mov r5,[r0+#0x1a]
0ded3c  mov r2,r4
0ded3e  add r2,#0x1
0ded40  mov [r0+#0x18],r2
0ded44  extp r5, #0x1
0ded46  movb RL2,[r4]
0ded48  cmpb RL3,RL2
0ded4a  jmpr cc_NE,0x0ded54
0ded4c  add r8,#0x1
0ded4e  cmp r8,#0x6
0ded50  jmpr cc_C,0x0ded24
0ded52  jmpr cc_UC,0x0ded56
0ded54  LAB_0ded54: bset 0xfd90.0x9
0ded56  LAB_0ded56: jb 0xfd90.0x3,0x0ded5e
0ded5a  jmpa cc_UC,0x0dee60
0ded5e  LAB_0ded5e: mov r4,[r0+#0x4]
0ded62  mov r5,[r0+#0x6]
0ded66  add r4,#0x7f4
0ded6a  extp r5, #0x1
0ded6c  mov r2,[r4]
0ded6e  mov [r0],r2
0ded70  movb 0xf414,0xff1c
0ded74  bclr r9.0x0
0ded76  mov r8,#0x0
0ded78  LAB_0ded78: jnb r9.0x0,0x0ded94
0ded7c  mov r4,#0x1
0ded7e  shl r4,r8
0ded80  mov r5,[r0]
0ded82  and r5,r4
0ded84  cmp r5,#0x0
0ded86  jmpr cc_NE,0x0deda8
0ded88  mov r8,#0xf
0ded8a  movb RL4,#0x6a
0ded8e  movb 0xf414,RL4
0ded92  jmpr cc_UC,0x0deda8
0ded94  LAB_0ded94: mov r4,#0x1
0ded96  shl r4,r8
0ded98  mov r5,[r0]
0ded9a  and r5,r4
0ded9c  cmp r5,#0x0
0ded9e  jmpr cc_EQ,0x0deda4
0deda0  bset r9.0x0
0deda2  jmpr cc_UC,0x0deda8
0deda4  LAB_0deda4: subb 0xf414,0xff1e
0deda8  LAB_0deda8: add r8,#0x1
0dedaa  cmp r8,#0x10
0dedae  jmpr cc_C,0x0ded78
0dedb0  movbz r4,0xf414
0dedb4  cmp r4,#0x1
0dedb6  jmpr cc_SLT,0x0dedc4
0dedb8  movb RL4,0xf414
0dedbc  cmpb RL4,#0x10
0dedc0  jmpr cc_UGT,0x0dedc4
0dedc2  bset 0xfd90.0x7
0dedc4  LAB_0dedc4: movb RL4,0xf414
0dedc8  cmpb RL4,#0x10
0dedcc  jmpr cc_C,0x0dedd4
0dedce  bset 0xfd90.0x8
0dedd0  jmpa cc_UC,0x0dee60
0dedd4  LAB_0dedd4: movb RL4,#0x65
0dedd8  movb 0xc046,RL4
0deddc  movb RL5,#0xac
0dede0  movb 0xc047,RL5
0dede4  movb RL3,#0xca
0dede8  movb 0xc048,RL3
0dedec  movb RL2,#0x35
0dedf0  movb 0xc049,RL2
0dedf4  movbz r4,0xf414
0dedf8  mov r5,#0x1
0dedfa  shl r5,r4
0dedfc  mov r4,[r0]
0dedfe  xor r4,r5
0dee00  mov [r0],r4
0dee02  extr #0x1
0dee04  bclr 0xff74.0x6
0dee06  mov r5,0xfe52
0dee0a  mov [r0+#0xe],r5
0dee0e  LAB_0dee0e: mov r4,0xfe52
0dee12  mov r5,[r0+#0xe]
0dee16  sub r4,r5
0dee18  cmp r4,#0x177
0dee1c  jmpr cc_ULE,0x0dee0e
0dee1e  bclr 0xff10.0xb
0dee20  nop
0dee22  nop
0dee24  mov r12,[r0+#0x4]
0dee28  mov r13,[r0+#0x6]
0dee2c  add r12,#0x7f4
0dee30  mov r4,r12
0dee32  mov r5,r13
0dee34  shl r5,#0xe
0dee36  or r4,r5
0dee38  mov r5,r13
0dee3a  shr r5,#0x2
0dee3c  mov r12,r4
0dee3e  mov r13,r5
0dee40  mov r14,r0
0dee42  mov r15,#0x2
0dee44  calls 0x0de4ee
0dee48  extr #0x1
0dee4a  bclr 0xff74.0x7
0dee4c  mov r4,0xfe52
0dee50  add r4,#0xbb
0dee54  mov 0xfe74,r4
0dee58  extr #0x1
0dee5a  bset 0xff74.0x6
0dee5c  bset 0xff10.0xb
0dee5e  nop
0dee60  LAB_0dee60: movb 0xc046,0xff1c
0dee64  movb 0xc047,0xff1c
0dee68  movb 0xc048,0xff1c
0dee6c  movb 0xc049,0xff1c
0dee70  add r0,#0x10
0dee74  mov r6,[r0+]
0dee76  mov r7,[r0+]
0dee78  mov r8,[r0+]
0dee7a  mov r9,[r0+]
0dee7c  add r0,#0x6
0dee7e  rets
*/
