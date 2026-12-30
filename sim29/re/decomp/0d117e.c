// sens_pedal_brk_fault_upd @ 0d117e  (242 bytes)

/* Called by 0d04d4: evaluates brake-switch/ABS/CAN fault flags 0xFD64.9..12 from 0xFDF4/0xFD22 and
   DTC status slots 0x9238A/94/B2 */

void sens_pedal_brk_fault_upd(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) == 0) {
    return;
  }
  uVar1 = v_sys_cfg_flags;
  if ((((uVar1 & 0x20) == 0) || (uVar1 = v_sys_cfg_flags, (uVar1 & 0x100) != 0)) ||
     (uVar1 = v_sys_cfg_flags, (uVar1 & 0x400) != 0)) {
    uVar1 = v_mon_ped_flags;
    v_mon_ped_flags = uVar1 & 0xfdff;
  }
  else {
    uVar1 = v_mon_ped_flags;
    v_mon_ped_flags = uVar1 | 0x200;
  }
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 | 0x1000;
  uVar1 = v_mon_flags_fd22;
  if (((uVar1 & 0x4000) == 0) ||
     ((*(ushort *)((uint3)((ushort)PTR_DAT_0923b2 & 0x3fff) + 0xf0000) & 0xf) == 0)) {
LAB_0d11bc:
    uVar1 = v_sys_cfg_flags;
    if (((uVar1 & 0x100) != 0) &&
       ((*(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) & 0xf) != 0)) {
      uVar1 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) goto LAB_0d1200;
    }
    uVar1 = v_sys_cfg_flags;
    if (((uVar1 & 0x400) != 0) &&
       ((*(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) & 0xf) != 0)) {
      uVar1 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) goto LAB_0d1200;
    }
  }
  else {
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) goto LAB_0d11bc;
LAB_0d1200:
    uVar1 = v_mon_ped_flags;
    v_mon_ped_flags = uVar1 | 0x400;
  }
  uVar1 = v_mon_flags_fd22;
  if (((uVar1 & 0x4000) == 0) &&
     ((*(ushort *)((uint3)((ushort)PTR_DAT_0923b2 & 0x3fff) + 0xf0000) & 0xf) != 0)) {
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) != 0) goto LAB_0d126c;
  }
  uVar1 = v_sys_cfg_flags;
  if (((uVar1 & 0x100) == 0) &&
     ((*(ushort *)((uint3)((ushort)PTR_DAT_09238a & 0x3fff) + 0xf0000) & 0xf) != 0)) {
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) != 0) goto LAB_0d126c;
  }
  uVar1 = v_sys_cfg_flags;
  if (((uVar1 & 0x400) == 0) &&
     ((*(ushort *)((uint3)((ushort)PTR_DAT_092394 & 0x3fff) + 0xf0000) & 0xf) != 0)) {
    uVar3 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) != 0) {
LAB_0d126c:
      uVar1 = v_mon_ped_flags;
      v_mon_ped_flags = uVar1 | 0x800;
      return;
    }
  }
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0d117e  jb 0xfdaa.0xc,0x0d1186
0d1182  jmpa cc_UC,0x0d126e
0d1186  LAB_0d1186: jnb 0xfdf4.0x5,0x0d1196
0d118a  jb 0xfdf4.0x8,0x0d1196
0d118e  jb 0xfdf4.0xa,0x0d1196
0d1192  bset 0xfd64.0x9
0d1194  jmpr cc_UC,0x0d1198
0d1196  LAB_0d1196: bclr 0xfd64.0x9
0d1198  LAB_0d1198: bset 0xfd64.0xc
0d119a  jnb 0xfd22.0xe,0x0d11bc
0d119e  mov r4,0x63b2
0d11a2  mov r5,[r4]
0d11a4  and r5,#0xf
0d11a8  cmp r5,#0x0
0d11aa  jmpr cc_EQ,0x0d11bc
0d11ac  mov r5,[r4]
0d11ae  shr r5,#0x5
0d11b0  and r5,#0x1
0d11b2  cmp r5,#0x0
0d11b4  bmovn 0xff10.0x6,0xff10.0x3
0d11b8  jb 0xff10.0x6,0x0d1200
0d11bc  LAB_0d11bc: jnb 0xfdf4.0x8,0x0d11de
0d11c0  mov r4,0x638a
0d11c4  mov r5,[r4]
0d11c6  and r5,#0xf
0d11ca  cmp r5,#0x0
0d11cc  jmpr cc_EQ,0x0d11de
0d11ce  mov r5,[r4]
0d11d0  shr r5,#0x5
0d11d2  and r5,#0x1
0d11d4  cmp r5,#0x0
0d11d6  bmovn 0xff10.0x6,0xff10.0x3
0d11da  jb 0xff10.0x6,0x0d1200
0d11de  LAB_0d11de: jnb 0xfdf4.0xa,0x0d1202
0d11e2  mov r4,0x6394
0d11e6  mov r5,[r4]
0d11e8  and r5,#0xf
0d11ec  cmp r5,#0x0
0d11ee  jmpr cc_EQ,0x0d1202
0d11f0  mov r5,[r4]
0d11f2  shr r5,#0x5
0d11f4  and r5,#0x1
0d11f6  cmp r5,#0x0
0d11f8  bmovn 0xff10.0x6,0xff10.0x3
0d11fc  jnb 0xff10.0x6,0x0d1202
0d1200  LAB_0d1200: bset 0xfd64.0xa
0d1202  LAB_0d1202: jb 0xfd22.0xe,0x0d1224
0d1206  mov r4,0x63b2
0d120a  mov r5,[r4]
0d120c  and r5,#0xf
0d1210  cmp r5,#0x0
0d1212  jmpr cc_EQ,0x0d1224
0d1214  mov r5,[r4]
0d1216  shr r5,#0x4
0d1218  and r5,#0x1
0d121a  cmp r5,#0x0
0d121c  bmovn 0xff10.0x6,0xff10.0x3
0d1220  jb 0xff10.0x6,0x0d126c
0d1224  LAB_0d1224: jb 0xfdf4.0x8,0x0d1246
0d1228  mov r4,0x638a
0d122c  mov r5,[r4]
0d122e  and r5,#0xf
0d1232  cmp r5,#0x0
0d1234  jmpr cc_EQ,0x0d1246
0d1236  mov r5,[r4]
0d1238  shr r5,#0x4
0d123a  and r5,#0x1
0d123c  cmp r5,#0x0
0d123e  bmovn 0xff10.0x6,0xff10.0x3
0d1242  jb 0xff10.0x6,0x0d126c
0d1246  LAB_0d1246: jb 0xfdf4.0xa,0x0d1268
0d124a  mov r4,0x6394
0d124e  mov r5,[r4]
0d1250  and r5,#0xf
0d1254  cmp r5,#0x0
0d1256  jmpr cc_EQ,0x0d1268
0d1258  mov r5,[r4]
0d125a  shr r5,#0x4
0d125c  and r5,#0x1
0d125e  cmp r5,#0x0
0d1260  bmovn 0xff10.0x6,0xff10.0x3
0d1264  jb 0xff10.0x6,0x0d126c
0d1268  LAB_0d1268: bclr 0xfd64.0xb
0d126a  rets
0d126c  LAB_0d126c: bset 0xfd64.0xb
0d126e  LAB_0d126e: rets
*/
