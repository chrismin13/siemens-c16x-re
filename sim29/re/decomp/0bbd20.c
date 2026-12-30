// cam_track_fault_rep @ 0bbd20  (280 bytes)

/* Reports closed-loop tracking fault id 0x57 (intake P0011) or 0x58 (exhaust P0014) via 0ae28c (S75
   twin 0bf398/0bf3c2) */

ushort cam_track_fault_rep(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar2 = v_cam_struct_ptr;
  if (sVar2 == -0x3482) {
    sVar2 = (short)(param_1 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092682 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092682 & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
    if ((sVar2 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092682 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((param_1 & 0xf) != 0)))) {
      obd_fault_report_deb(0x57,param_1 & 0xff,DAT_0f170d,DAT_0f1763,1);
      uVar3 = PSW;
    }
    uVar3 = PSW;
    uVar1 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = *(ushort *)((uint3)((ushort)PTR_DAT_092682 & 0x3fff) + 0xf0000);
    uVar3 = PSW;
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  }
  else {
    sVar2 = (short)(param_1 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_09268c & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_09268c & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
    if ((sVar2 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_09268c & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((param_1 & 0xf) != 0)))) {
      obd_fault_report_deb(0x58,param_1 & 0xff,DAT_0f170d,DAT_0f1763,1);
      uVar3 = PSW;
    }
    uVar3 = PSW;
    uVar1 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = *(ushort *)((uint3)((ushort)PTR_DAT_09268c & 0x3fff) + 0xf0000);
    uVar3 = PSW;
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  }
  return uVar1 >> 8 & 1;
}


/* ---- disassembly ----
0bbd20  mov [-r0],r6
0bbd22  mov r6,r12
0bbd24  mov r4,0xcdac
0bbd28  cmp r4,#0xcb7e
0bbd2c  jmpr cc_NE,0x0bbdb2
0bbd2e  movbz r5,RL6
0bbd30  and r5,#0x10
0bbd34  ashr r5,#0x4
0bbd36  mov r2,0x6682
0bbd3a  and r5,#0x1
0bbd3c  shl r5,#0x4
0bbd3e  mov r3,[r2]
0bbd40  and r3,#0xffef
0bbd44  or r3,r5
0bbd46  shr r5,#0x4
0bbd48  mov [r2],r3
0bbd4a  cmp r5,#0x0
0bbd4c  jmpr cc_EQ,0x0bbd8e
0bbd4e  jmpr cc_UC,0x0bbd50
0bbd50  LAB_0bbd50: mov r4,0x6682
0bbd54  mov r5,[r4]
0bbd56  jnb r5.0x9,0x0bbd6c
0bbd5a  jmpr cc_UC,0x0bbd5c
0bbd5c  LAB_0bbd5c: movbz r4,RL6
0bbd5e  and r4,#0xf
0bbd62  cmp r4,#0x0
0bbd64  jmpr cc_NE,0x0bbd6c
0bbd66  jmpr cc_UC,0x0bbd68
0bbd68  LAB_0bbd68: movb RL4,#0x0
0bbd6a  jmpr cc_UC,0x0bbd8a
0bbd6c  LAB_0bbd6c: mov r4,#0x1
0bbd6e  mov [-r0],r4
0bbd70  mov r12,#0x57
0bbd74  movbz r13,RL6
0bbd76  movbz r14,0x170d
0bbd7a  movbz r15,0x1763
0bbd7e  calls 0x0ae28c
0bbd82  add r0,#0x2
0bbd84  movb RL4,#0x0
0bbd86  bmov r4.0x0,0xff10.0x6
0bbd8a  LAB_0bbd8a: movbs r4,RL4
0bbd8c  jmpr cc_UC,0x0bbd9a
0bbd8e  LAB_0bbd8e: mov r4,0x6682
0bbd92  mov r5,[r4]
0bbd94  shr r5,#0x8
0bbd96  and r5,#0x1
0bbd98  mov r4,r5
0bbd9a  LAB_0bbd9a: cmp r4,#0x0
0bbd9c  bmovn 0xff10.0x6,0xff10.0x3
0bbda0  mov r4,0x6682
0bbda4  mov r5,[r4]
0bbda6  shr r5,#0x8
0bbda8  and r5,#0x1
0bbdaa  cmp r5,#0x0
0bbdac  bmovn 0xff10.0x6,0xff10.0x3
0bbdb0  jmpr cc_UC,0x0bbe34
0bbdb2  LAB_0bbdb2: movbz r4,RL6
0bbdb4  and r4,#0x10
0bbdb8  ashr r4,#0x4
0bbdba  mov r5,0x668c
0bbdbe  and r4,#0x1
0bbdc0  shl r4,#0x4
0bbdc2  mov r2,[r5]
0bbdc4  and r2,#0xffef
0bbdc8  or r2,r4
0bbdca  shr r4,#0x4
0bbdcc  mov [r5],r2
0bbdce  cmp r4,#0x0
0bbdd0  jmpr cc_EQ,0x0bbe12
0bbdd2  jmpr cc_UC,0x0bbdd4
0bbdd4  LAB_0bbdd4: mov r4,0x668c
0bbdd8  mov r5,[r4]
0bbdda  jnb r5.0x9,0x0bbdf0
0bbdde  jmpr cc_UC,0x0bbde0
0bbde0  LAB_0bbde0: movbz r4,RL6
0bbde2  and r4,#0xf
0bbde6  cmp r4,#0x0
0bbde8  jmpr cc_NE,0x0bbdf0
0bbdea  jmpr cc_UC,0x0bbdec
0bbdec  LAB_0bbdec: movb RL4,#0x0
0bbdee  jmpr cc_UC,0x0bbe0e
0bbdf0  LAB_0bbdf0: mov r4,#0x1
0bbdf2  mov [-r0],r4
0bbdf4  mov r12,#0x58
0bbdf8  movbz r13,RL6
0bbdfa  movbz r14,0x170d
0bbdfe  movbz r15,0x1763
0bbe02  calls 0x0ae28c
0bbe06  add r0,#0x2
0bbe08  movb RL4,#0x0
0bbe0a  bmov r4.0x0,0xff10.0x6
0bbe0e  LAB_0bbe0e: movbs r4,RL4
0bbe10  jmpr cc_UC,0x0bbe1e
0bbe12  LAB_0bbe12: mov r4,0x668c
0bbe16  mov r5,[r4]
0bbe18  shr r5,#0x8
0bbe1a  and r5,#0x1
0bbe1c  mov r4,r5
0bbe1e  LAB_0bbe1e: cmp r4,#0x0
0bbe20  bmovn 0xff10.0x6,0xff10.0x3
0bbe24  mov r4,0x668c
0bbe28  mov r5,[r4]
0bbe2a  shr r5,#0x8
0bbe2c  and r5,#0x1
0bbe2e  cmp r5,#0x0
0bbe30  bmovn 0xff10.0x6,0xff10.0x3
0bbe34  LAB_0bbe34: mov r6,[r0+]
0bbe36  rets
*/
