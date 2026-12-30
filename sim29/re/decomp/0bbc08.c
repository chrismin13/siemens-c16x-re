// cam_park_fault_rep @ 0bbc08  (280 bytes)

/* Reports park/range fault id 0x6A (intake P0011) or 0x6C (exhaust P0014) via 0ae28c (S75 twin
   0bf340) */

ushort cam_park_fault_rep(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar2 = v_cam_struct_ptr;
  if (sVar2 == -0x3482) {
    sVar2 = (short)(param_1 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092740 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092740 & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
    if ((sVar2 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092740 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((param_1 & 0xf) != 0)))) {
      obd_fault_report_deb(0x6a,param_1 & 0xff,DAT_0f1734,DAT_0f178a,1);
      uVar3 = PSW;
    }
    uVar3 = PSW;
    uVar1 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = *(ushort *)((uint3)((ushort)PTR_DAT_092740 & 0x3fff) + 0xf0000);
    uVar3 = PSW;
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  }
  else {
    sVar2 = (short)(param_1 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092754 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092754 & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
    if ((sVar2 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092754 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((param_1 & 0xf) != 0)))) {
      obd_fault_report_deb(0x6c,param_1 & 0xff,DAT_0f1734,DAT_0f178a,1);
      uVar3 = PSW;
    }
    uVar3 = PSW;
    uVar1 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = *(ushort *)((uint3)((ushort)PTR_DAT_092754 & 0x3fff) + 0xf0000);
    uVar3 = PSW;
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  }
  return uVar1 >> 8 & 1;
}


/* ---- disassembly ----
0bbc08  mov [-r0],r6
0bbc0a  mov r6,r12
0bbc0c  mov r4,0xcdac
0bbc10  cmp r4,#0xcb7e
0bbc14  jmpr cc_NE,0x0bbc9a
0bbc16  movbz r5,RL6
0bbc18  and r5,#0x10
0bbc1c  ashr r5,#0x4
0bbc1e  mov r2,0x6740
0bbc22  and r5,#0x1
0bbc24  shl r5,#0x4
0bbc26  mov r3,[r2]
0bbc28  and r3,#0xffef
0bbc2c  or r3,r5
0bbc2e  shr r5,#0x4
0bbc30  mov [r2],r3
0bbc32  cmp r5,#0x0
0bbc34  jmpr cc_EQ,0x0bbc76
0bbc36  jmpr cc_UC,0x0bbc38
0bbc38  LAB_0bbc38: mov r4,0x6740
0bbc3c  mov r5,[r4]
0bbc3e  jnb r5.0x9,0x0bbc54
0bbc42  jmpr cc_UC,0x0bbc44
0bbc44  LAB_0bbc44: movbz r4,RL6
0bbc46  and r4,#0xf
0bbc4a  cmp r4,#0x0
0bbc4c  jmpr cc_NE,0x0bbc54
0bbc4e  jmpr cc_UC,0x0bbc50
0bbc50  LAB_0bbc50: movb RL4,#0x0
0bbc52  jmpr cc_UC,0x0bbc72
0bbc54  LAB_0bbc54: mov r4,#0x1
0bbc56  mov [-r0],r4
0bbc58  mov r12,#0x6a
0bbc5c  movbz r13,RL6
0bbc5e  movbz r14,0x1734
0bbc62  movbz r15,0x178a
0bbc66  calls 0x0ae28c
0bbc6a  add r0,#0x2
0bbc6c  movb RL4,#0x0
0bbc6e  bmov r4.0x0,0xff10.0x6
0bbc72  LAB_0bbc72: movbs r4,RL4
0bbc74  jmpr cc_UC,0x0bbc82
0bbc76  LAB_0bbc76: mov r4,0x6740
0bbc7a  mov r5,[r4]
0bbc7c  shr r5,#0x8
0bbc7e  and r5,#0x1
0bbc80  mov r4,r5
0bbc82  LAB_0bbc82: cmp r4,#0x0
0bbc84  bmovn 0xff10.0x6,0xff10.0x3
0bbc88  mov r4,0x6740
0bbc8c  mov r5,[r4]
0bbc8e  shr r5,#0x8
0bbc90  and r5,#0x1
0bbc92  cmp r5,#0x0
0bbc94  bmovn 0xff10.0x6,0xff10.0x3
0bbc98  jmpr cc_UC,0x0bbd1c
0bbc9a  LAB_0bbc9a: movbz r4,RL6
0bbc9c  and r4,#0x10
0bbca0  ashr r4,#0x4
0bbca2  mov r5,0x6754
0bbca6  and r4,#0x1
0bbca8  shl r4,#0x4
0bbcaa  mov r2,[r5]
0bbcac  and r2,#0xffef
0bbcb0  or r2,r4
0bbcb2  shr r4,#0x4
0bbcb4  mov [r5],r2
0bbcb6  cmp r4,#0x0
0bbcb8  jmpr cc_EQ,0x0bbcfa
0bbcba  jmpr cc_UC,0x0bbcbc
0bbcbc  LAB_0bbcbc: mov r4,0x6754
0bbcc0  mov r5,[r4]
0bbcc2  jnb r5.0x9,0x0bbcd8
0bbcc6  jmpr cc_UC,0x0bbcc8
0bbcc8  LAB_0bbcc8: movbz r4,RL6
0bbcca  and r4,#0xf
0bbcce  cmp r4,#0x0
0bbcd0  jmpr cc_NE,0x0bbcd8
0bbcd2  jmpr cc_UC,0x0bbcd4
0bbcd4  LAB_0bbcd4: movb RL4,#0x0
0bbcd6  jmpr cc_UC,0x0bbcf6
0bbcd8  LAB_0bbcd8: mov r4,#0x1
0bbcda  mov [-r0],r4
0bbcdc  mov r12,#0x6c
0bbce0  movbz r13,RL6
0bbce2  movbz r14,0x1734
0bbce6  movbz r15,0x178a
0bbcea  calls 0x0ae28c
0bbcee  add r0,#0x2
0bbcf0  movb RL4,#0x0
0bbcf2  bmov r4.0x0,0xff10.0x6
0bbcf6  LAB_0bbcf6: movbs r4,RL4
0bbcf8  jmpr cc_UC,0x0bbd06
0bbcfa  LAB_0bbcfa: mov r4,0x6754
0bbcfe  mov r5,[r4]
0bbd00  shr r5,#0x8
0bbd02  and r5,#0x1
0bbd04  mov r4,r5
0bbd06  LAB_0bbd06: cmp r4,#0x0
0bbd08  bmovn 0xff10.0x6,0xff10.0x3
0bbd0c  mov r4,0x6754
0bbd10  mov r5,[r4]
0bbd12  shr r5,#0x8
0bbd14  and r5,#0x1
0bbd16  cmp r5,#0x0
0bbd18  bmovn 0xff10.0x6,0xff10.0x3
0bbd1c  LAB_0bbd1c: mov r6,[r0+]
0bbd1e  rets
*/
