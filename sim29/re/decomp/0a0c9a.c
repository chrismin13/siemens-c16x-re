// cam_crk_diag_boot_init @ 0a0c9a  (74 bytes)

/* Boot init (0dd90c): loads intake cam tooth refs 0xE06B/C from NVM 0xC27B/C, nominal window
   0xE06F/70/71 from 0xF185C/D/0xF1846, fast-deb count 0xE06A, and refreshes 0xFD20.7 from DTC 0x08
    */

ushort cam_crk_diag_boot_init(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  v_cam_in_fast_deb = (DAT_0f1765 >> 1) + 1;
  uVar1 = v_nvm_cam_in_tooth0;
  v_cam_in_tooth0 = uVar1;
  uVar1 = v_nvm_cam_in_tooth1;
  v_cam_in_tooth1 = uVar1;
  DAT_00e06f = c_cam_in_tooth_nom0;
  DAT_00e070 = c_cam_in_tooth_nom1;
  DAT_00e071 = DAT_0f1846;
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd20;
  uVar4 = PSW;
  uVar3 = DAT_00fd20;
  DAT_00fd20 = uVar3 & 0xff7f | ((uVar4 & 0x40) >> 6) << 7;
  return *(ushort *)((uint3)((ushort)PTR_DAT_09236c & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0a0c9a  movbz r4,0x1765
0a0c9e  shr r4,#0x1
0a0ca0  addb RL4,#0x1
0a0ca2  movb 0xe06a,RL4
0a0ca6  movb RL5,0xc27b
0a0caa  movb 0xe06b,RL5
0a0cae  movb RL3,0xc27c
0a0cb2  movb 0xe06c,RL3
0a0cb6  movb RL2,0x185c
0a0cba  movb 0xe06f,RL2
0a0cbe  movb RL1,0x185d
0a0cc2  movb 0xe070,RL1
0a0cc6  movb RL4,0x1846
0a0cca  movb 0xe071,RL4
0a0cce  mov r4,0x636c
0a0cd2  mov r5,[r4]
0a0cd4  shr r5,#0x8
0a0cd6  and r5,#0x1
0a0cd8  cmp r5,#0x0
0a0cda  bmovn 0xff10.0x6,0xff10.0x3
0a0cde  bmov 0xfd20.0x7,0xff10.0x6
0a0ce2  rets
*/
