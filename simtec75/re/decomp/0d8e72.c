// lam_o2_up_switch_count @ 0d8e72  (320 bytes)

/* upstream O2 rich/lean comparator: >0x70840 (601 mV) rich, <0x7083A (298 mV) lean, debounce map
   0x73375=0 */

void lam_o2_up_switch_count(void)

{
  ushort uVar1;
  byte *pbVar2;
  ushort uVar3;
  short sVar4;
  byte bVar5;
  
  sVar4 = v_lam_obj_ptr;
  if (((v_lam_cl_flags & 1) != 0) ||
     ((*(ushort *)((uint3)(v_lam_obj_ptr + 0x68U & 0x3fff) + 0x70000) & 1) != 0)) {
    uVar1 = v_lam_obj_ptr + 0x68;
    if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 8) != 0) {
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfff7;
      if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 4) == 0) {
        *(undefined1 *)((uint3)(sVar4 + 0x6cU & 0x3fff) + 0x70000) = 0;
      }
      else {
        *(undefined1 *)((uint3)(sVar4 + 0x6dU & 0x3fff) + 0x70000) = 0;
      }
    }
    if ((v_lam_cl_flags & 1) == 0) {
      *(undefined2 *)((uint3)(sVar4 + 0x70U & 0x3fff) + 0x70000) = 0;
    }
    else if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 4) == 0) {
      uVar3 = sVar4 + 0x6c;
      if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != -1) {
        *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + '\x01';
      }
    }
    else {
      uVar3 = sVar4 + 0x6d;
      if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != -1) {
        *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + '\x01';
      }
    }
    if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x10) != 0) {
      lib_axis_set_a_u8(0xacd,0x1c,v_rpm32);
      lib_axis_set_b_u16((short)&ax_lam_o2_up_switch_count_7105e,0x1c,v_air_charge_pred);
      bVar5 = lib_split2d_u8((short)&m_o2_up_switch_deb,0x1c);
      pbVar2 = (byte *)(sVar4 + 0x95);
      if (bVar5 == *pbVar2 || bVar5 < *pbVar2) {
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffef;
      }
      else {
        *(char *)((uint3)((ushort)pbVar2 & 0x3fff) + 0x70000) =
             *(char *)((uint3)((ushort)pbVar2 & 0x3fff) + 0x70000) + '\x01';
      }
    }
    if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x10) == 0) {
      if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 4) == 0) {
        if (*(ushort *)((uint3)(sVar4 + 0x6aU & 0x3fff) + 0x70000) < c_o2_up_lean_thr) {
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 4;
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
        }
      }
      else if (c_o2_up_rich_thr < *(ushort *)((uint3)(sVar4 + 0x6aU & 0x3fff) + 0x70000)) {
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfffb;
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 8;
        uVar3 = sVar4 + 0x70;
        if (*(short *)((uint3)(uVar3 & 0x3fff) + 0x70000) != -1) {
          *(short *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(uVar3 & 0x3fff) + 0x70000) + 1;
        }
        *(undefined1 *)((uint3)(sVar4 + 0x6eU & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(sVar4 + 0x6dU & 0x3fff) + 0x70000);
      }
      if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 8) != 0) {
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x10;
        *(undefined1 *)((uint3)(sVar4 + 0x95U & 0x3fff) + 0x70000) = 0;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0d8e72  mov [-r0],r9
0d8e74  mov [-r0],r8
0d8e76  mov r8,0xf5ec
0d8e7a  jb 0xfdb6.0x0,0x0d8e8a
0d8e7e  mov r12,[r8+#0x68]
0d8e82  jb r12.0x0,0x0d8e8a
0d8e86  jmpa cc_UC,0x0d8fac
0d8e8a  LAB_0d8e8a: mov r9,r8
0d8e8c  add r9,#0x68
0d8e90  mov r12,[r9]
0d8e92  jnb r12.0x3,0x0d8eb2
0d8e96  mov r12,[r9]
0d8e98  and r12,#0xfff7
0d8e9c  mov [r9],r12
0d8e9e  mov r12,[r9]
0d8ea0  jnb r12.0x2,0x0d8eac
0d8ea4  movb RL1,#0x0
0d8ea6  movb [r8+#0x6d],RL1
0d8eaa  jmpr cc_UC,0x0d8eb2
0d8eac  LAB_0d8eac: movb RL1,#0x0
0d8eae  movb [r8+#0x6c],RL1
0d8eb2  LAB_0d8eb2: jnb 0xfdb6.0x0,0x0d8ee8
0d8eb6  mov r12,[r9]
0d8eb8  jnb r12.0x2,0x0d8ed2
0d8ebc  mov r12,r8
0d8ebe  add r12,#0x6d
0d8ec2  movb RL1,[r12]
0d8ec4  cmpb RL1,#0xff
0d8ec8  jmpr cc_NC,0x0d8eee
0d8eca  movb RL1,[r12]
0d8ecc  addb RL1,#0x1
0d8ece  movb [r12],RL1
0d8ed0  jmpr cc_UC,0x0d8eee
0d8ed2  LAB_0d8ed2: mov r12,r8
0d8ed4  add r12,#0x6c
0d8ed8  movb RL1,[r12]
0d8eda  cmpb RL1,#0xff
0d8ede  jmpr cc_NC,0x0d8eee
0d8ee0  movb RL1,[r12]
0d8ee2  addb RL1,#0x1
0d8ee4  movb [r12],RL1
0d8ee6  jmpr cc_UC,0x0d8eee
0d8ee8  LAB_0d8ee8: mov r12,#0x0
0d8eea  mov [r8+#0x70],r12
0d8eee  LAB_0d8eee: mov r12,[r9]
0d8ef0  jnb r12.0x4,0x0d8f3c
0d8ef4  mov r12,#0xacd
0d8ef8  mov r13,#0x1c
0d8efc  movbz r14,0xcada
0d8f00  calls 0x0a3002
0d8f04  mov r12,#0x105e
0d8f08  mov r13,#0x1c
0d8f0c  mov r14,0xd6de
0d8f10  calls 0x0a310a
0d8f14  mov r12,#0x3375
0d8f18  mov r13,#0x1c
0d8f1c  calls 0x0a31d8
0d8f20  mov r12,r8
0d8f22  add r12,#0x95
0d8f26  mov r1,r12
0d8f28  cmpb RL4,[r1]
0d8f2a  jmpr cc_UGT,0x0d8f36
0d8f2c  mov r12,[r9]
0d8f2e  and r12,#0xffef
0d8f32  mov [r9],r12
0d8f34  jmpr cc_UC,0x0d8f3c
0d8f36  LAB_0d8f36: movb RL1,[r12]
0d8f38  addb RL1,#0x1
0d8f3a  movb [r12],RL1
0d8f3c  LAB_0d8f3c: mov r12,[r9]
0d8f3e  jb r12.0x4,0x0d8fac
0d8f42  mov r12,[r9]
0d8f44  jnb r12.0x2,0x0d8f80
0d8f48  mov r12,[r8+#0x6a]
0d8f4c  cmp r12,0x840
0d8f50  jmpr cc_ULE,0x0d8f98
0d8f52  mov r12,[r9]
0d8f54  and r12,#0xfffb
0d8f58  mov [r9],r12
0d8f5a  mov r12,[r9]
0d8f5c  or r12,#0x8
0d8f60  mov [r9],r12
0d8f62  mov r12,r8
0d8f64  add r12,#0x70
0d8f68  mov r13,[r12]
0d8f6a  cmp r13,#0xffff
0d8f6e  jmpr cc_NC,0x0d8f76
0d8f70  mov r13,[r12]
0d8f72  add r13,#0x1
0d8f74  mov [r12],r13
0d8f76  LAB_0d8f76: movb RL1,[r8+#0x6d]
0d8f7a  movb [r8+#0x6e],RL1
0d8f7e  jmpr cc_UC,0x0d8f98
0d8f80  LAB_0d8f80: mov r12,[r8+#0x6a]
0d8f84  cmp r12,0x83a
0d8f88  jmpr cc_NC,0x0d8f98
0d8f8a  mov r12,[r9]
0d8f8c  or r12,#0x4
0d8f8e  mov [r9],r12
0d8f90  mov r12,[r9]
0d8f92  or r12,#0x8
0d8f96  mov [r9],r12
0d8f98  LAB_0d8f98: mov r12,[r9]
0d8f9a  jnb r12.0x3,0x0d8fac
0d8f9e  mov r12,[r9]
0d8fa0  or r12,#0x10
0d8fa4  mov [r9],r12
0d8fa6  movb RL1,#0x0
0d8fa8  movb [r8+#0x95],RL1
0d8fac  LAB_0d8fac: mov r8,[r0+]
0d8fae  mov r9,[r0+]
0d8fb0  rets
*/
