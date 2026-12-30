// nvm_cal_vid_flush @ 099b1c  (246 bytes)

/* Power-down flash commit (called by 0d1460): verifies 12-B build IDs (0xF0010/20/30 vs
   0x9013C/48/54), stages cal/VID in ext RAM, calls bootloader flash erase via 0x0020A (magic 'e' AC
   CA 35, sector 0x0F0000), then programs cal 099cd6 and VID 099e22 */

void nvm_cal_vid_flush(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fdaa;
  if ((uVar5 & 4) != 0) {
    uVar4 = 0xfee0;
    uVar5 = 0;
    do {
      sVar3 = (short)uVar4 >> 0xf;
      uVar4 = uVar4 << 1 | -sVar3;
      if ((-sVar3 != 0) &&
         (((*(char *)((uint3)(uVar5 + 0x10 & 0x3fff) + 0xf0000) != *(char *)((uint3)uVar5 + 0x9013c)
           || (*(char *)((uint3)(uVar5 + 0x20 & 0x3fff) + 0xf0000) !=
               *(char *)((uint3)uVar5 + 0x90148))) ||
          (*(char *)((uint3)(uVar5 + 0x30 & 0x3fff) + 0xf0000) != *(char *)((uint3)uVar5 + 0x90154))
          ))) {
        uVar5 = DAT_00fdaa;
        DAT_00fdaa = uVar5 & 0xfffb;
        break;
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0xc);
  }
  uVar5 = DAT_00fdaa;
  if (((uVar5 & 4) != 0) || (uVar5 = DAT_00fdaa, (uVar5 & 8) != 0)) {
    __atomic(4);
    uVar2 = PSW;
    uVar1 = PSW;
    uVar1 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xf7ff;
    uVar5 = DAT_00fdaa;
    if (((uVar5 & 8) == 0) || (uVar5 = DAT_00fdaa, (uVar5 & 4) != 0)) {
      uVar5 = DAT_00fdaa;
      if (((uVar5 & 4) != 0) && (uVar5 = DAT_00fdaa, (uVar5 & 8) == 0)) {
        nvm_vid_overlay_check();
        uVar1 = DAT_00fdaa;
        uVar5 = DAT_00fdaa;
        uVar4 = DAT_00fdaa;
        DAT_00fdaa = uVar4 & 0xfff7 | ((uVar5 & 0x10) >> 4) << 3;
      }
    }
    else {
      nvm_cal_flash_to_ram(uVar2);
      uVar5 = DAT_00fdaa;
      DAT_00fdaa = uVar5 | 4;
    }
    DAT_00c046 = 0x65;
    DAT_00c047 = 0xac;
    DAT_00c048 = 0xca;
    DAT_00c049 = 0x35;
    __atomic(2);
    ADDRSEL2 = 0x504;
    DAT_00c090 = 0;
    DAT_00c092 = 0xf;
    DAT_00c04a = 0x20;
    sys_call_far_r4r5();
    uVar5 = DAT_00fd0a;
    if ((uVar5 & 2) != 0) {
      uVar5 = DAT_00fdaa;
      if ((uVar5 & 4) != 0) {
        nvm_cal_ram_to_flash();
        uVar5 = DAT_00fdaa;
        DAT_00fdaa = uVar5 & 0xfffb;
      }
      uVar5 = DAT_00fdaa;
      if ((uVar5 & 8) != 0) {
        nvm_vid_ram_to_flash();
        uVar5 = DAT_00fdaa;
        DAT_00fdaa = uVar5 & 0xfff7;
      }
    }
    __atomic(2);
    PSW = uVar2;
    uVar2 = PSW;
    uVar2 = PSW;
    uVar2 = PSW;
  }
  return;
}


/* ---- disassembly ----
099b1c  mov [-r0],r9
099b1e  mov [-r0],r8
099b20  jnb 0xfdaa.0x2,0x099b68
099b24  mov r8,#0xfee0
099b28  mov r9,#0x0
099b2a  LAB_099b2a: mov r4,r8
099b2c  rol r4,#0x1
099b2e  mov r8,r4
099b30  mov r4,#0x1
099b32  and r4,r8
099b34  cmp r4,#0x0
099b36  jmpr cc_EQ,0x099b60
099b38  movb RL4,[r9+#0x10]
099b3c  movb RL5,[r9+#0x413c]
099b40  cmpb RL4,RL5
099b42  jmpr cc_NE,0x099b5c
099b44  movb RL4,[r9+#0x20]
099b48  movb RL5,[r9+#0x4148]
099b4c  cmpb RL4,RL5
099b4e  jmpr cc_NE,0x099b5c
099b50  movb RL4,[r9+#0x30]
099b54  movb RL5,[r9+#0x4154]
099b58  cmpb RL4,RL5
099b5a  jmpr cc_EQ,0x099b60
099b5c  LAB_099b5c: bclr 0xfdaa.0x2
099b5e  jmpr cc_UC,0x099b68
099b60  LAB_099b60: add r9,#0x1
099b62  cmp r9,#0xc
099b66  jmpr cc_C,0x099b2a
099b68  LAB_099b68: jb 0xfdaa.0x2,0x099b74
099b6c  jb 0xfdaa.0x3,0x099b74
099b70  jmpa cc_UC,0x099c0c
099b74  LAB_099b74: atomic #0x4
099b76  push 0xff10
099b78  nop
099b7a  bclr 0xff10.0xb
099b7c  nop
099b7e  jnb 0xfdaa.0x3,0x099b8e
099b82  jb 0xfdaa.0x2,0x099b8e
099b86  calls 0x099a8a
099b8a  bset 0xfdaa.0x2
099b8c  jmpr cc_UC,0x099b9e
099b8e  LAB_099b8e: jnb 0xfdaa.0x2,0x099b9e
099b92  jb 0xfdaa.0x3,0x099b9e
099b96  calls 0x099b12
099b9a  bmov 0xfdaa.0x3,0xfdaa.0x4
099b9e  LAB_099b9e: movb RL4,#0x65
099ba2  movb 0xc046,RL4
099ba6  movb RL5,#0xac
099baa  movb 0xc047,RL5
099bae  movb RL3,#0xca
099bb2  movb 0xc048,RL3
099bb6  movb RL2,#0x35
099bba  movb 0xc049,RL2
099bbe  atomic #0x2
099bc0  mov 0xfe1a,#0x504
099bc4  nop
099bc6  mov r4,#0x0
099bc8  mov r5,#0xf
099bca  mov 0xc090,r4
099bce  mov 0xc092,r5
099bd2  movb RL4,#0x20
099bd6  movb 0xc04a,RL4
099bda  extp 0x0, #0x1
099bde  mov r4,0x20a
099be2  extp 0x0, #0x1
099be6  mov r5,0x20c
099bea  calls 0x0df536
099bee  jnb 0xfd0a.0x1,0x099c06
099bf2  jnb 0xfdaa.0x2,0x099bfc
099bf6  calls 0x099cd6
099bfa  bclr 0xfdaa.0x2
099bfc  LAB_099bfc: jnb 0xfdaa.0x3,0x099c06
099c00  calls 0x099e22
099c04  bclr 0xfdaa.0x3
099c06  LAB_099c06: atomic #0x2
099c08  pop 0xff10
099c0a  nop
099c0c  LAB_099c0c: mov r8,[r0+]
099c0e  mov r9,[r0+]
099c10  rets
*/
