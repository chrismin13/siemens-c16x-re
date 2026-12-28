// sys_ols_diag_read @ 0cb83a  (584 bytes)

/* gap function (table 0x9140C): serializes all Oil Life System counters/flags into diagnostic tx
   buffer [0xF422++] */

void sys_ols_diag_read(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e42c._1_1_;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = (undefined1)DAT_00e42c;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = v_ols_rem_days._1_1_;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = (undefined1)v_ols_rem_days;
  if ((v_misf_ols_ped_flags & 0x80) == 0) {
    uVar2 = v_diag_req_ptr & 0x3fff;
    v_diag_req_ptr = v_diag_req_ptr + 1;
    *(undefined1 *)((uint3)uVar2 + 0x70000) = 0x55;
  }
  else {
    uVar2 = v_diag_req_ptr & 0x3fff;
    v_diag_req_ptr = v_diag_req_ptr + 1;
    *(undefined1 *)((uint3)uVar2 + 0x70000) = 0xaa;
  }
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e69b;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e69a;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e699;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e698;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e69f;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e69e;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e69d;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e69c;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = v_ols_rem_fuel2._1_1_;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = (undefined1)v_ols_rem_fuel2;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = v_ols_cmd;
  uVar2 = 0;
  do {
    uVar1 = v_diag_req_ptr & 0x3fff;
    v_diag_req_ptr = v_diag_req_ptr + 1;
    *(undefined1 *)((uint3)uVar1 + 0x70000) = (&v_ols_hist_bytes)[uVar2];
    uVar2 = uVar2 + 1;
  } while (uVar2 < 6);
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = v_ols_rem_fuel1._1_1_;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = (undefined1)v_ols_rem_fuel1;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e420._1_1_;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = (undefined1)DAT_00e420;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = v_ols_rem_dist._1_1_;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = (undefined1)v_ols_rem_dist;
  uVar2 = 0;
  do {
    uVar1 = v_diag_req_ptr & 0x3fff;
    v_diag_req_ptr = v_diag_req_ptr + 1;
    *(undefined1 *)((uint3)uVar1 + 0x70000) = (&v_ols_diag_pcts)[uVar2];
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = v_ols_limit_mask;
  if ((v_misf_ols_ped_flags & 0x100) == 0) {
    uVar2 = v_diag_req_ptr & 0x3fff;
    v_diag_req_ptr = v_diag_req_ptr + 1;
    *(undefined1 *)((uint3)uVar2 + 0x70000) = 0x55;
  }
  else {
    uVar2 = v_diag_req_ptr & 0x3fff;
    v_diag_req_ptr = v_diag_req_ptr + 1;
    *(undefined1 *)((uint3)uVar2 + 0x70000) = 0xaa;
  }
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = DAT_00e434._1_1_;
  uVar2 = v_diag_req_ptr & 0x3fff;
  v_diag_req_ptr = v_diag_req_ptr + 1;
  *(undefined1 *)((uint3)uVar2 + 0x70000) = (undefined1)DAT_00e434;
  return;
}


/* ---- disassembly ----
0cb83a  mov r12,0xf422
0cb83e  mov r13,0xf422
0cb842  add r13,#0x1
0cb844  mov 0xf422,r13
0cb848  movb [r12],0xe42d
0cb84c  mov r12,0xf422
0cb850  mov r13,0xf422
0cb854  add r13,#0x1
0cb856  mov 0xf422,r13
0cb85a  movb [r12],0xe42c
0cb85e  mov r12,0xf422
0cb862  mov r13,0xf422
0cb866  add r13,#0x1
0cb868  mov 0xf422,r13
0cb86c  movb [r12],0xe42f
0cb870  mov r12,0xf422
0cb874  mov r13,0xf422
0cb878  add r13,#0x1
0cb87a  mov 0xf422,r13
0cb87e  movb [r12],0xe42e
0cb882  jnb 0xfd64.0x7,0x0cb89c
0cb886  movb RL1,#0xaa
0cb88a  mov r12,0xf422
0cb88e  mov r13,0xf422
0cb892  add r13,#0x1
0cb894  mov 0xf422,r13
0cb898  movb [r12],RL1
0cb89a  jmpr cc_UC,0x0cb8b0
0cb89c  LAB_0cb89c: movb RL1,#0x55
0cb8a0  mov r12,0xf422
0cb8a4  mov r13,0xf422
0cb8a8  add r13,#0x1
0cb8aa  mov 0xf422,r13
0cb8ae  movb [r12],RL1
0cb8b0  LAB_0cb8b0: mov r12,0xf422
0cb8b4  mov r13,0xf422
0cb8b8  add r13,#0x1
0cb8ba  mov 0xf422,r13
0cb8be  movb [r12],0xe69b
0cb8c2  mov r12,0xf422
0cb8c6  mov r13,0xf422
0cb8ca  add r13,#0x1
0cb8cc  mov 0xf422,r13
0cb8d0  movb [r12],0xe69a
0cb8d4  mov r12,0xf422
0cb8d8  mov r13,0xf422
0cb8dc  add r13,#0x1
0cb8de  mov 0xf422,r13
0cb8e2  movb [r12],0xe699
0cb8e6  mov r12,0xf422
0cb8ea  mov r13,0xf422
0cb8ee  add r13,#0x1
0cb8f0  mov 0xf422,r13
0cb8f4  movb [r12],0xe698
0cb8f8  mov r12,0xf422
0cb8fc  mov r13,0xf422
0cb900  add r13,#0x1
0cb902  mov 0xf422,r13
0cb906  movb [r12],0xe69f
0cb90a  mov r12,0xf422
0cb90e  mov r13,0xf422
0cb912  add r13,#0x1
0cb914  mov 0xf422,r13
0cb918  movb [r12],0xe69e
0cb91c  mov r12,0xf422
0cb920  mov r13,0xf422
0cb924  add r13,#0x1
0cb926  mov 0xf422,r13
0cb92a  movb [r12],0xe69d
0cb92e  mov r12,0xf422
0cb932  mov r13,0xf422
0cb936  add r13,#0x1
0cb938  mov 0xf422,r13
0cb93c  movb [r12],0xe69c
0cb940  mov r12,0xf422
0cb944  mov r13,0xf422
0cb948  add r13,#0x1
0cb94a  mov 0xf422,r13
0cb94e  movb [r12],0xe41b
0cb952  mov r12,0xf422
0cb956  mov r13,0xf422
0cb95a  add r13,#0x1
0cb95c  mov 0xf422,r13
0cb960  movb [r12],0xe41a
0cb964  mov r12,0xf422
0cb968  mov r13,0xf422
0cb96c  add r13,#0x1
0cb96e  mov 0xf422,r13
0cb972  movb [r12],0xc901
0cb976  mov r12,#0x0
0cb978  LAB_0cb978: movb RL1,[r12+#0xcb1b]
0cb97c  mov r13,0xf422
0cb980  mov r14,0xf422
0cb984  add r14,#0x1
0cb986  mov 0xf422,r14
0cb98a  movb [r13],RL1
0cb98c  add r12,#0x1
0cb98e  cmp r12,#0x6
0cb990  jmpr cc_C,0x0cb978
0cb992  mov r12,0xf422
0cb996  mov r13,0xf422
0cb99a  add r13,#0x1
0cb99c  mov 0xf422,r13
0cb9a0  movb [r12],0xe41d
0cb9a4  mov r12,0xf422
0cb9a8  mov r13,0xf422
0cb9ac  add r13,#0x1
0cb9ae  mov 0xf422,r13
0cb9b2  movb [r12],0xe41c
0cb9b6  mov r12,0xf422
0cb9ba  mov r13,0xf422
0cb9be  add r13,#0x1
0cb9c0  mov 0xf422,r13
0cb9c4  movb [r12],0xe421
0cb9c8  mov r12,0xf422
0cb9cc  mov r13,0xf422
0cb9d0  add r13,#0x1
0cb9d2  mov 0xf422,r13
0cb9d6  movb [r12],0xe420
0cb9da  mov r12,0xf422
0cb9de  mov r13,0xf422
0cb9e2  add r13,#0x1
0cb9e4  mov 0xf422,r13
0cb9e8  movb [r12],0xe427
0cb9ec  mov r12,0xf422
0cb9f0  mov r13,0xf422
0cb9f4  add r13,#0x1
0cb9f6  mov 0xf422,r13
0cb9fa  movb [r12],0xe426
0cb9fe  mov r12,#0x0
0cba00  LAB_0cba00: movb RL1,[r12+#0xcb22]
0cba04  mov r13,0xf422
0cba08  mov r14,0xf422
0cba0c  add r14,#0x1
0cba0e  mov 0xf422,r14
0cba12  movb [r13],RL1
0cba14  add r12,#0x1
0cba16  cmp r12,#0x8
0cba1a  jmpr cc_C,0x0cba00
0cba1c  mov r12,0xf422
0cba20  mov r13,0xf422
0cba24  add r13,#0x1
0cba26  mov 0xf422,r13
0cba2a  movb [r12],0xcb30
0cba2e  jnb 0xfd64.0x8,0x0cba48
0cba32  movb RL1,#0xaa
0cba36  mov r12,0xf422
0cba3a  mov r13,0xf422
0cba3e  add r13,#0x1
0cba40  mov 0xf422,r13
0cba44  movb [r12],RL1
0cba46  jmpr cc_UC,0x0cba5c
0cba48  LAB_0cba48: movb RL1,#0x55
0cba4c  mov r12,0xf422
0cba50  mov r13,0xf422
0cba54  add r13,#0x1
0cba56  mov 0xf422,r13
0cba5a  movb [r12],RL1
0cba5c  LAB_0cba5c: mov r12,0xf422
0cba60  mov r13,0xf422
0cba64  add r13,#0x1
0cba66  mov 0xf422,r13
0cba6a  movb [r12],0xe435
0cba6e  mov r12,0xf422
0cba72  mov r13,0xf422
0cba76  add r13,#0x1
0cba78  mov 0xf422,r13
0cba7c  movb [r12],0xe434
0cba80  rets
*/
