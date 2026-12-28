// can2_hw_init @ 09bbba  (270 bytes)

/* CAN2 at 0xEE00: CSR 0x074B, BTR 0x2701 (500 kbit/s), masks; 15 message objects from table 0x9347C
   (MCR 0x5599 rx / 0x55A5 tx) */

void can2_hw_init(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  DAT_072e00 = 0x74b;
  DAT_072e02 = 0x100;
  DAT_072e04 = 0x2701;
  DAT_072e06 = 0xffff;
  DAT_072e08 = 0xffff;
  DAT_072e0a = 0xf8ff;
  DAT_072e0c = 0xffff;
  c_flt_rec_p0220_2e0e = 0xf8ff;
  bVar4 = 0;
  uVar5 = 0xee10;
  do {
    if ((1 << (ushort)bVar4 & DAT_00fbb2) == 0) {
      *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 0x5555;
      *(undefined2 *)((uint3)(uVar5 + 2 & 0x3fff) + 0x70000) = 0xffff;
      *(undefined2 *)((uint3)(uVar5 + 4 & 0x3fff) + 0x70000) = 0xffff;
      *(undefined1 *)((uint3)(uVar5 + 6 & 0x3fff) + 0x70000) = 0;
    }
    else {
      uVar1 = *(ushort *)((uint3)bVar4 * 2 + 0xfbb4);
      sVar2 = *(short *)((uint3)(uVar1 + 6 & 0x3fff) + 0x70000);
      uVar3 = sVar2 + 1;
      if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) >> 1 == 0) {
        uVar6 = 0x5599;
      }
      else {
        uVar6 = SUB32(&m_cam_ex_fl_warm_data,0);
      }
      *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = uVar6;
      *(undefined2 *)((uint3)(uVar5 + 2 & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000);
      *(ushort *)((uint3)(uVar5 + 4 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 + 2 & 0x3fff) + 0x70000) & 0xf8ff;
      *(char *)((uint3)(uVar5 + 6 & 0x3fff) + 0x70000) =
           (char)(((ushort)*(byte *)((uint3)(sVar2 + 3U & 0x3fff) + 0x70000) << 2 |
                   (ushort)(*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) >> 1) << 1 |
                  (*(ushort *)(uVar1 + 2) & 0x100) >> 6) << 2);
    }
    can2_memcpy_thunk(uVar5 + 7,0xb516,8);
    (&DAT_00e78e)[bVar4] = 0;
    uVar5 = uVar5 + 0x10;
    bVar4 = bVar4 + 1;
  } while (bVar4 < 0xf);
  DAT_072e00 = DAT_072e00 & 0xffbe;
  return;
}


/* ---- disassembly ----
09bbba  mov [-r0],r8
09bbbc  mov [-r0],r6
09bbbe  sub r0,#0x2
09bbc0  mov r12,#0xee00
09bbc4  mov r13,#0x74b
09bbc8  mov [r12],r13
09bbca  mov r12,#0xee02
09bbce  mov r8,#0x100
09bbd2  mov [r12],r8
09bbd4  mov r12,#0xee04
09bbd8  mov r6,#0x2701
09bbdc  mov [r12],r6
09bbde  mov r12,#0xee06
09bbe2  mov r14,#0xffff
09bbe6  mov [r12],r14
09bbe8  mov r12,#0xee08
09bbec  mov [r12],r14
09bbee  mov r12,#0xee0a
09bbf2  mov r15,#0xf8ff
09bbf6  mov [r12],r15
09bbf8  mov r12,#0xee0c
09bbfc  mov [r12],r14
09bbfe  mov r12,#0xee0e
09bc02  mov [r12],r15
09bc04  movb RL6,#0x0
09bc06  mov r8,#0xee10
09bc0a  LAB_09bc0a: movbz r12,RL6
09bc0c  mov r13,#0x1
09bc0e  shl r13,r12
09bc10  and r13,0xfbb2
09bc14  jmpr cc_EQ,0x09bc78
09bc16  movbz r13,RL6
09bc18  shl r13,#0x1
09bc1a  mov r12,[r13+#0xfbb4]
09bc1e  mov r13,[r12+#0x6]
09bc22  mov r14,r13
09bc24  add r14,#0x1
09bc26  mov [r0],r14
09bc28  movb RL1,[r14]
09bc2a  movbz r1,RL1
09bc2c  shr r1,#0x1
09bc2e  jmpr cc_EQ,0x09bc36
09bc30  mov r14,#0x55a5
09bc34  jmpr cc_UC,0x09bc3a
09bc36  LAB_09bc36: mov r14,#0x5599
09bc3a  LAB_09bc3a: mov [r8],r14
09bc3c  mov r14,[r12]
09bc3e  mov [r8+#0x2],r14
09bc42  mov r14,r12
09bc44  add r14,#0x2
09bc46  mov r12,[r14]
09bc48  and r12,#0xf8ff
09bc4c  mov [r8+#0x4],r12
09bc50  movb RL1,[r13+#0x3]
09bc54  movbz r12,RL1
09bc56  shl r12,#0x2
09bc58  mov r13,[r0]
09bc5a  movb RL1,[r13]
09bc5c  movbz r1,RL1
09bc5e  shr r1,#0x1
09bc60  shl r1,#0x1
09bc62  or r12,r1
09bc64  mov r14,[r14]
09bc66  and r14,#0x100
09bc6a  shr r14,#0x6
09bc6c  or r12,r14
09bc6e  shl r12,#0x2
09bc70  mov r1,r12
09bc72  movb [r8+#0x6],RL1
09bc76  jmpr cc_UC,0x09bc90
09bc78  LAB_09bc78: mov r12,#0x5555
09bc7c  mov [r8],r12
09bc7e  mov r13,#0xffff
09bc82  mov [r8+#0x2],r13
09bc86  mov [r8+#0x4],r13
09bc8a  movb RL1,#0x0
09bc8c  movb [r8+#0x6],RL1
09bc90  LAB_09bc90: mov r12,r8
09bc92  add r12,#0x7
09bc94  mov r13,#0xb516
09bc98  mov r14,#0x8
09bc9a  calls 0x09bf64
09bc9e  mov r12,#0x0
09bca0  movbz r13,RL6
09bca2  shl r13,#0x1
09bca4  mov [r13+#0xe78e],r12
09bca8  add r8,#0x10
09bcac  addb RL6,#0x1
09bcae  cmpb RL6,#0xf
09bcb2  jmpr cc_C,0x09bc0a
09bcb4  mov r12,#0xee00
09bcb8  mov r8,[r12]
09bcba  and r8,#0xffbe
09bcbe  mov [r12],r8
09bcc0  add r0,#0x2
09bcc2  mov r6,[r0+]
09bcc4  mov r8,[r0+]
09bcc6  rets
*/
