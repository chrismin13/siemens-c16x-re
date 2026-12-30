// obd_fault_boot_init @ 0addec  (578 bytes)

/* Boot init (called by 0b031c): clears runtime bits (4,9,10) & resets flag-0x100 faults across all
   127 records, backs off MAF/O2 fail counters via lib_sub_sat_u8 */

void obd_fault_boot_init(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  ushort uVar5;
  
  uVar5 = 0;
  do {
    uVar2 = *(ushort *)((uint3)(uVar5 * 10) + 0x9231e);
    uVar3 = uVar5 * 10 + 0x631c;
    uVar1 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xffef;
    uVar1 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfbff;
    if ((uVar2 & 0x100) != 0) {
      uVar1 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfeff;
      *(undefined1 *)
       ((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + 3U & 0x3fff) + 0xf0000) = 0;
      uVar1 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfff0;
    }
    uVar1 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfdff;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0x7f);
  if ((*(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_09262a & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092628 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1782,DAT_0f172c);
      DAT_00c589 = uVar4;
    }
    else {
      DAT_00c589 = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_092634 & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092632 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1783,DAT_0f172d);
      DAT_00c58d = uVar4;
    }
    else {
      DAT_00c58d = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_09263e & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_09263c & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1785,DAT_0f172f);
      DAT_00c591 = uVar4;
    }
    else {
      DAT_00c591 = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_092648 & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092646 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1786,DAT_0f1730);
      DAT_00c595 = uVar4;
    }
    else {
      DAT_00c595 = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_092652 & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_092650 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1784,DAT_0f172e);
      DAT_00c599 = uVar4;
    }
    else {
      DAT_00c599 = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_09265c & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_09265a & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f177f,DAT_0f1729);
      DAT_00c59d = uVar4;
    }
    else {
      DAT_00c59d = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_0924cc & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f178f,DAT_0f1739);
      DAT_00c4fd = uVar4;
    }
    else {
      DAT_00c4fd = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_0924e0 & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_0924de & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1791,DAT_0f173b);
      DAT_00c505 = uVar4;
    }
    else {
      DAT_00c505 = 0;
    }
  }
  if ((*(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0x100) != 0) {
    if ((DAT_0924d6 & 0x100) == 0) {
      *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0xfeff;
      uVar4 = lib_sub_sat_u8(DAT_0f1790,DAT_0f173a);
      DAT_00c501 = uVar4;
    }
    else {
      DAT_00c501 = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0addec  mov [-r0],r9
0addee  mov [-r0],r8
0addf0  mov [-r0],r6
0addf2  mov r9,#0x0
0addf4  LAB_0addf4: mov r6,r9
0addf6  shl r6,#0x2
0addf8  add r6,r9
0addfa  shl r6,#0x1
0addfc  mov r8,[r6+#0x631e]
0ade00  mov r1,#0x631c
0ade04  add r1,r6
0ade06  mov r4,[r1]
0ade08  mov r5,[r4]
0ade0a  and r5,#0xffef
0ade0e  mov [r4],r5
0ade10  mov r4,[r1]
0ade12  mov r5,[r4]
0ade14  and r5,#0xfbff
0ade18  mov [r4],r5
0ade1a  mov r4,#0x100
0ade1e  and r4,r8
0ade20  cmp r4,#0x0
0ade22  jmpr cc_EQ,0x0ade40
0ade24  mov r4,[r1]
0ade26  mov r5,[r4]
0ade28  and r5,#0xfeff
0ade2c  mov [r4],r5
0ade2e  movb RL4,#0x0
0ade30  mov r5,[r1]
0ade32  movb [r5+#0x3],RL4
0ade36  mov r4,[r1]
0ade38  mov r5,[r4]
0ade3a  and r5,#0xfff0
0ade3e  mov [r4],r5
0ade40  LAB_0ade40: mov r4,[r1]
0ade42  mov r5,[r4]
0ade44  and r5,#0xfdff
0ade48  mov [r4],r5
0ade4a  add r9,#0x1
0ade4c  cmp r9,#0x7f
0ade50  jmpr cc_C,0x0addf4
0ade52  mov r4,0x6628
0ade56  mov r5,[r4]
0ade58  jnb r5.0x8,0x0ade86
0ade5c  mov r5,0x662a
0ade60  and r5,#0x100
0ade64  cmp r5,#0x0
0ade66  jmpr cc_NE,0x0ade82
0ade68  mov r5,[r4]
0ade6a  and r5,#0xfeff
0ade6e  mov [r4],r5
0ade70  movbz r12,0x1782
0ade74  movbz r13,0x172c
0ade78  calls 0x099064
0ade7c  movb 0xc589,RL4
0ade80  jmpr cc_UC,0x0ade86
0ade82  LAB_0ade82: movb 0xc589,0xff1c
0ade86  LAB_0ade86: mov r4,0x6632
0ade8a  mov r5,[r4]
0ade8c  jnb r5.0x8,0x0adeba
0ade90  mov r5,0x6634
0ade94  and r5,#0x100
0ade98  cmp r5,#0x0
0ade9a  jmpr cc_NE,0x0adeb6
0ade9c  mov r5,[r4]
0ade9e  and r5,#0xfeff
0adea2  mov [r4],r5
0adea4  movbz r12,0x1783
0adea8  movbz r13,0x172d
0adeac  calls 0x099064
0adeb0  movb 0xc58d,RL4
0adeb4  jmpr cc_UC,0x0adeba
0adeb6  LAB_0adeb6: movb 0xc58d,0xff1c
0adeba  LAB_0adeba: mov r4,0x663c
0adebe  mov r5,[r4]
0adec0  jnb r5.0x8,0x0adeee
0adec4  mov r5,0x663e
0adec8  and r5,#0x100
0adecc  cmp r5,#0x0
0adece  jmpr cc_NE,0x0adeea
0aded0  mov r5,[r4]
0aded2  and r5,#0xfeff
0aded6  mov [r4],r5
0aded8  movbz r12,0x1785
0adedc  movbz r13,0x172f
0adee0  calls 0x099064
0adee4  movb 0xc591,RL4
0adee8  jmpr cc_UC,0x0adeee
0adeea  LAB_0adeea: movb 0xc591,0xff1c
0adeee  LAB_0adeee: mov r4,0x6646
0adef2  mov r5,[r4]
0adef4  jnb r5.0x8,0x0adf22
0adef8  mov r5,0x6648
0adefc  and r5,#0x100
0adf00  cmp r5,#0x0
0adf02  jmpr cc_NE,0x0adf1e
0adf04  mov r5,[r4]
0adf06  and r5,#0xfeff
0adf0a  mov [r4],r5
0adf0c  movbz r12,0x1786
0adf10  movbz r13,0x1730
0adf14  calls 0x099064
0adf18  movb 0xc595,RL4
0adf1c  jmpr cc_UC,0x0adf22
0adf1e  LAB_0adf1e: movb 0xc595,0xff1c
0adf22  LAB_0adf22: mov r4,0x6650
0adf26  mov r5,[r4]
0adf28  jnb r5.0x8,0x0adf56
0adf2c  mov r5,0x6652
0adf30  and r5,#0x100
0adf34  cmp r5,#0x0
0adf36  jmpr cc_NE,0x0adf52
0adf38  mov r5,[r4]
0adf3a  and r5,#0xfeff
0adf3e  mov [r4],r5
0adf40  movbz r12,0x1784
0adf44  movbz r13,0x172e
0adf48  calls 0x099064
0adf4c  movb 0xc599,RL4
0adf50  jmpr cc_UC,0x0adf56
0adf52  LAB_0adf52: movb 0xc599,0xff1c
0adf56  LAB_0adf56: mov r4,0x665a
0adf5a  mov r5,[r4]
0adf5c  jnb r5.0x8,0x0adf8a
0adf60  mov r5,0x665c
0adf64  and r5,#0x100
0adf68  cmp r5,#0x0
0adf6a  jmpr cc_NE,0x0adf86
0adf6c  mov r5,[r4]
0adf6e  and r5,#0xfeff
0adf72  mov [r4],r5
0adf74  movbz r12,0x177f
0adf78  movbz r13,0x1729
0adf7c  calls 0x099064
0adf80  movb 0xc59d,RL4
0adf84  jmpr cc_UC,0x0adf8a
0adf86  LAB_0adf86: movb 0xc59d,0xff1c
0adf8a  LAB_0adf8a: mov r4,0x64ca
0adf8e  mov r5,[r4]
0adf90  jnb r5.0x8,0x0adfbe
0adf94  mov r5,0x64cc
0adf98  and r5,#0x100
0adf9c  cmp r5,#0x0
0adf9e  jmpr cc_NE,0x0adfba
0adfa0  mov r5,[r4]
0adfa2  and r5,#0xfeff
0adfa6  mov [r4],r5
0adfa8  movbz r12,0x178f
0adfac  movbz r13,0x1739
0adfb0  calls 0x099064
0adfb4  movb 0xc4fd,RL4
0adfb8  jmpr cc_UC,0x0adfbe
0adfba  LAB_0adfba: movb 0xc4fd,0xff1c
0adfbe  LAB_0adfbe: mov r4,0x64de
0adfc2  mov r5,[r4]
0adfc4  jnb r5.0x8,0x0adff2
0adfc8  mov r5,0x64e0
0adfcc  and r5,#0x100
0adfd0  cmp r5,#0x0
0adfd2  jmpr cc_NE,0x0adfee
0adfd4  mov r5,[r4]
0adfd6  and r5,#0xfeff
0adfda  mov [r4],r5
0adfdc  movbz r12,0x1791
0adfe0  movbz r13,0x173b
0adfe4  calls 0x099064
0adfe8  movb 0xc505,RL4
0adfec  jmpr cc_UC,0x0adff2
0adfee  LAB_0adfee: movb 0xc505,0xff1c
0adff2  LAB_0adff2: mov r4,0x64d4
0adff6  mov r5,[r4]
0adff8  jnb r5.0x8,0x0ae026
0adffc  mov r5,0x64d6
0ae000  and r5,#0x100
0ae004  cmp r5,#0x0
0ae006  jmpr cc_NE,0x0ae022
0ae008  mov r5,[r4]
0ae00a  and r5,#0xfeff
0ae00e  mov [r4],r5
0ae010  movbz r12,0x1790
0ae014  movbz r13,0x173a
0ae018  calls 0x099064
0ae01c  movb 0xc501,RL4
0ae020  jmpr cc_UC,0x0ae026
0ae022  LAB_0ae022: movb 0xc501,0xff1c
0ae026  LAB_0ae026: mov r6,[r0+]
0ae028  mov r8,[r0+]
0ae02a  mov r9,[r0+]
0ae02c  rets
*/
