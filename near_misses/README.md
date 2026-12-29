# Near misses

Drafts that are close but do **not** match yet. They are not built, not linked and not counted
as progress. Help closing the remaining C/C++ targets is welcome. Check the
[live coverage report](https://github.com/gustavocanepa/gt4-decomp/blob/progress/report.json)
and [coverage map](../knowledge/coverage-map.md) before choosing an address.

To try one:

    python tools/match.py check ADDR near_misses/func_ADDR.cpp

Notes on what has already been tried are in `knowledge/attempts.jsonl` (search for the address
in lowercase); please read them first. When a function matches, send a pull request that adds the
source under `src/` and removes the draft here. The rules in `tools/asm_policy.py` apply.

The table is a historical draft snapshot (not a fresh compiler check or the current backlog).

The drafts for 00498B28 and 004A7FA8 reproduce the bytes only with a steering form
(do { } while (0) wrappers, SET64 packet macros, single-use pointer helpers); the counts in the
table are for their natural form. They were taken out of `src/` on 2026-12-20.

The drafts for 0011A2D8, 0039A480, 004522D8 and 0049B850 also contain do { } while (0)
wrappers that change the generated code (checked 2026-12-22: written as a plain block, as plain
statements or as an inline function, the code differs). Their first count is for the plain form;
the figure in brackets is the draft as written, which the rules do not accept.

D92 policy audit (2026-12-22): the drafts for 003814A0, 003CA698, 0052B6A0, 00423DD8, 003B8EA0,
004A0F68, 004AB6D8 and 00580CD8 depend on constructs the rules do not accept (single-use pointer
aliases, `*&x` forms, a single-use parameter copy, volatile on memory that is not MMIO). Their first
count is for the form without them; the figure in brackets is the draft as written. The volatile in
004A0F68, 004AB6D8 and 00580CD8 is on state shared with interrupt handlers (DMA/VIF path flags,
CD client globals), which a ruling may yet accept as semantic.

D99 profile re-sweep (2026-12-22): the clean forms of 004A0F68 and 00580CD8 do best under
ee-gcc2.96-nogcse (78) and ee-gcc2.9-O1 (137); their first counts are those figures (the drafts as written
keep their own profile). 003EC2B8 and 00564B18 were counted under the excluded nosched1 profile and are
now judged under the allowed ones.

D100 ruling (2026-12-22): the 00611CF0 draft reuses its start index as the constant 1 stored to four
fields (a reused unrelated local, not accepted); its first count (40) is for literal 1 stores.

D100 ruling (2026-12-22): the 00549258 draft's READ_LE32 macro expands to four inline asm statements
(two per read), over the limit of two; its first count (10) is for the asm-free packed-field form.

D103 (2026-12-22): 00423DD8 is now the clean inline Rot constructor form (10 of 34, no local copy of
the angle); the by-value constructor parameter gives retail's addressable copy of the angle.

D104 (2026-12-22): 0052B6A0 now writes size1/size2 through an inline header_size(&flags, &size) helper
(no *& forms): 2 of 267 policy-clean.

D105 (2026-12-22): rulings: the 0052B6A0 pointer-out header_size helper and the if (qwc) guard inside the
shared reserve() helper are accepted; 0049B540 joins at 49 of 195 in that clean helper form.

D107 (2026-12-22): history hunt: 00564B18 is now the C constructor-body form from work/D1/b18_h1.cpp,
11 of 35 under the default profile (the C++ constructor form was 14).

D115 (2026-12-22): 004A0F68 is now a clean form (only the DMA register volatile) with the list removal
written in the function body, 58 of 117 under ee-gcc2.96-nogcse (the clean form was 78).

D119 (2026-12-22): 003905B0 binds the virtual call's result to a const Vec3 & instead of a single-use
`Vec3 *pp = &p` alias (still 3 of 44; a plain copy is 43).
D286 (ruling): the call is now spelled as a real C++ virtual call (Obj declares 7 virtuals before
`Vec3 get(f32)`) instead of the hand-built VEntry delta/fn call; still 3 of 44.

D287 (ruling): 001C9468 writes the six zeroed words at 0x3C..0x50 as two 3-int arrays cleared
pairwise by index, which explains the store interleave of the earlier field form; still 2 of 82.

D123 (2026-12-22): 003F9340 added at 3 of 75 (default profile), from the tracker form r105/v9340.
00560778 added at 5 of 195 (tracker form r130/0778 was 7; ring now stored before the cache flush).

D124 (2026-12-22): 005654E0 added at 5 of 110, from the tracker form res4/5654e0/slots_after_kind.

D129 (2026-12-22): 00403260 added at 16 of 606 (the as-written draft without its pb/pa/g aliases).

D131 (2026-12-22): 004A0F68 58 -> 56 (count = 0x78 declared after the early return; found by
tools/regsearch.py run with its do { } while (0) recipes disabled).
004B1C70 10 -> 8 (func_00577F80 declared throw(); translation-unit context search, tools/tu_context.py).

D132 (2026-12-22): 0049B540 49 -> 47 (bx read after by and z; ruling: order of independent field-read
initialisations accepted).
003FFD10 167 (447 long) -> 93 of 445: half computed after the ang initialiser in the third block (regsearch).

D177/D178 (2026-12-22): 004A0F68 56 -> 55 (count = 0x78 after the callback id init; the second
func_005B72A8 after the h2/prev local inits; the removal written if (!prev) ... else; ruling: guided
local-init order plus a natural if inversion accepted).

D382 (2026-12-24, ruling): 004A0F68 55 -> 52. The wait loop is written as a guarded real do-while,
`if (flag) { count = 0x78; do { ... } while (flag); }`, an accepted natural loop shape: count is
set and used only inside the guard and the guard is the same flag test. The climb's 51 form, which
spells the channel head as `*(&((Spr2 *)s)->chan[ch].head)`, stays rejected (contrived address spelling).

D384 (2026-12-24): 0055D890 252 -> 109 of 317. The pitch-update flag `int update = 0;` is
declared just before the `if (changed)` level block instead of after it (declaration placement only;
found by the seeded climb, whose other changes, a moved levelDirty/levelL store, were rejected).

D400 (2026-12-25): 0055D890 109 -> 107 of 317. The right output level `s32 r = v * gainR / 127 *
p->scaleR >> 14;` is computed before the left one (`s32 l = ...`); both are side-effect-free local
computations from values already loaded, with no store or call between them, so only their order
changes (found by the all-site rewrite tables; the moved levelDirty/levelL/levelR stores stay rejected).

D385 (2026-12-24, ruling): 004A0F68 52 -> 50. `Node *self_node = &local;` (declared after the
early return) is a multi-use pointer to the local node, used for the list insert and the removal
identity compare, while local.id / local.next stay direct; accepted like other multi-use pointers to a
local or array element. The climb's 49 form (scope block + `*(&...)` spelling) stays rejected.

D389 (2026-12-24): 001CB3A0 135/163 -> 127/165 by match.py (149 -> 139 of 177 at true length). The
two skip tests in the LUN loop are written `if (self->probe.get() != 0) continue;` before
`if (lun->status != 0) continue;`; both are side-effect-free reads (get() is a const inline accessor), so
the order is equivalent. The climb hits that also changed callee prototypes or moved calls were rejected.

D179/D180 (2026-12-22): 003F8D70 added at 74 of 169 (mode = self[0xF81A] read before the flags & 1
early return; ruling: an early side-effect-free field read is natural). 004A6290: the clean plain form
reaches 90 of 130 (set64(t) written after set32(p + 8) and the fl read; ruled natural; kept in the
tracker, work/r275/cand_004A6290_90.cpp; this file stays the do-while form).
D220 (ruling): 004A6290 clean best 89 of 130 (the s->cur update written after p[3]/p[1], the store
order of the file's reserve() helper; work/r315/cand_004A6290_89.cpp).
D229 (ruling): 004A6290 clean best 90 of 130 (work/r325/best_004A6290_90.cpp): the last quad is written
through set32 like the loop's quads. The 89 form wrote that quad by hand (reg, w0, w4, against set32's
w0, w4, reg): a mixed-style variant, not used.
D300 (ruling): the D229 90 form is retracted: its head quads were stored non-sequentially (p+8 before
p+4/p+12) and its set64/set32 helpers wrote their fields in opposite orders. The strict sequential form
(set64 p+4, set32 p+8, set64 p+12; unused reserve() helper dropped) is 99 of 130:
work/r397/clean_004A6290_99.cpp. This file stays the do-while form.
D447 (ruling): the 99 form is retracted (the flags4A read sat ahead of the p + 4 / p + 8 packet
stores; retail reads it after them). This file now holds the faithful 102 of 130 text.

D308 (ruling): 00530630 as written (2 of 308) stores src.b before src.a, a non-sequential store order (the D300 rule); the 2 is retracted. The strict sequential form (src.a = 1; src.b = D_0064B47C->a) is 32 of 308: work/r405/clean_00530630_32.c (from work/r404/0630/seq.c). This file stays the as-written form.

D309 (rulings): 005B2808 as written (2 of 40) mixes h->arg with direct D_00889A40.func and stores arg before func (non-sequential); retracted. The consistent, sequential form (h->func then h->arg) is 9 of 40: work/r406/clean_005B2808_9.c. 00336068 as written (2 of 98) tests count > one - 1, a contrived compare kept to defeat cse, and uses a single-use constant two; rejected. The natural form (count >= one, no two) is 84 of 98 at true length: work/r406/clean_00336068_84.cpp. Both files stay the as-written forms. D313 CORRECTION: named constant locals are an accepted class, so two = 2 is acceptable; only the contrived count > one - 1 compare is rejected. The strict clean count for 00336068 is 8 of 98 (count >= one with one/two named constants): work/r405/6068/ge_one.cpp (copy work/r410/clean_00336068_8.cpp).

D312 (ruling): 003CA698 clean count 28 of 268 (work/r408/clean_003CA698_28.cpp): multi-use component
pointers px/py/pz (&pt[i].x/.y/.z, 4/2/4 uses) used consistently for every pt[i] access, Vec3 pt[4],
no po alias. The D92 rejection applied to the old single-use aliases alongside po; the file stays as written (3).

D320 (ruling): 00394C20 as written (3 of 35) stores the listener fields f18, f20, f8, fC, f10, f14, f1C
non-sequentially (D300 rule, no matched sibling idiom); retracted. The sequential form is 9 of 35:
work/r416/4c20/seq.cpp (copy work/r417/clean_00394C20_9.cpp). The file stays as written.

D330 (ruling): 00580CD8 clean count 156 of 186 (work/r426/clean_00580CD8_156.c): volatile only on the CD
client flags D_00655EE0/EE8/EEC/EF8, which the matched libcdvd sources in src/libstream/unit_0057A128 declare
volatile themselves (state shared with the RPC callbacks); D_00655EE4 and D_00655F08 stay plain as in the
matched files. The as-written 4 (volatile on EE4/F08 too) stays rejected; that is the open owner question.

D332 (ruling): 004A4DE0 and 004A4F48 now store the IMAGE tag in sequential order in Entry::image()
(data, then reg); counts unchanged (13 and 25).

D343 (ruling): 00423DD8 is 2 of 34 in the idiom of its matched sibling func_00425670 (the same
sincos): `float a = angle;` bound to sincos's const float & (the matched precedent supersedes the D92
objection to a single-use parameter copy) and the single-use value `float sy = s * in[1];`; was 9.
Left: retail loads c before s from the sincos outputs.

D364 (ruling): 005654E0 names the 2-bit kind field value as `u64 kindBits = 3;` at the top of case 1, used as `e->flags & (kindBits << 56)`. It is an accepted named constant local (not a reused or unrelated constant, no do-while or alias), and it takes the row from 5 to 3 of 110.

D359 (ruling, applied D360): 00216988 declares func_004A6668 void, as its matched definition and three matched callers do. The f32 return it had scored 3 but was an unfaithful signature that changed codegen, so the clean count is 12/303.

D351 (ruling): 003CA168 is 14 of 320 with func_004860E8 declared as its matched definition and the
matched caller func_0042DAE0 declare it, (f32 *keys, int count, f32 t). The earlier 12 declared it
float-first (t, keys, count): the registers are the same, but gcc emits the argument copies in
prototype order, so that was an unfaithful signature (same class as the rejected 0039A908 return-self
and 00421828 Out * forms).

D188/D189 (2026-12-23): 003F8D70 back to its natural order, 117 of 169 (ruling). The 74 of 169 form
read mode = self[0xF81A] before the flags & 1 early return; retail reads it after that return, so the
early read was a row-alignment workaround and is not used. The natural text is certified as the
original up to register allocation (time in $v1 instead of $a1, plus one copy).

D190/D191 (2026-12-23, rulings): 003E8790 re-judged without reusing kind (flags >> 6) as the loop-2
mask 0x33 (a reused unrelated local): its own edges local, 11 of 262 (the reuse gave 5). 00548E20:
the 0xFF case now returns 0 instead of falling off an int function (undefined behaviour): 2 of 97
(12 before; the earlier note that return 0 changed the layout no longer holds). 005303F0: cleaner
equal form (no api local, buf after the settings stores), still 11 of 99.

D197 (2026-12-23, clean-form profile sweep): 0011A2D8's clean form (the do-while as a plain
statement) is 89 of 122 under the default profile (strict aliasing lets five loads move ahead of
the stores, and every row that moves then agrees with retail); 94 under no-strict-aliasing.
00580CD8 corrected to 157: the 137 recorded by D99 came from ee-gcc2.9-O1, whose 0x90 frame does
not match retail's 0xB0 (2.9-991111 gives 0xB0), so it was a row-alignment artifact.

D198 (2026-12-23, ruling): 004522D8's 17 needed volatile on a RAM local (union VuOut v, pinning a
re-read): rejected as non-MMIO volatile; the clean form is 29 of 54.

D198: 004A7FA8's natural form (the packet stores as static inline functions) drops from 127 to 74
of 128 once its single-use aliases (char *r, Quad *t) are removed (an oracle climb found the first).

D199 (2026-12-23, rulings): 004A7FA8's 72 (d[0] stored after d[1]/d[2]) is a non-sequential store
order found by search and is not accepted; 74 stays. 00611CF0's literal-1 form (40) still reused vol
for two values and had single-use y/b7 locals; the strict clean form is 47 of 164.

D201 (2026-12-23, ruling): 004AB6D8's clean form with the path3 if/else written negated first
(equivalent branch order) is 124 of 150.

D203 (2026-12-23, ruling): 003814A0's clean form with the info test written if (info < 0) first
(equivalent branch order) is 377 of 458.

D208 (2026-12-23, ruling): 004C0D78 (tracker only, no file here): the faithful clean form reads
o->entries at every use, as retail does after func_004C3850, and is 99 of 109
(work/r303/0d78_oe.cpp). The earlier 94 text cached o->entries across that call; it was unfaithful
and is not used.

D209 (2026-12-23, ruling): 00578598 is asm-only and out of scope under the current policy: retail
uses $at (sra $at, $a1, 31; or $a0, $a0, $at), which gcc never allocates, so the code is asm text.

D212 (2026-12-23, ruling): 004B1C70 and 00548E20 match byte for byte when their lwl/lwr asm
intrinsics are marked __asm__ volatile (work/r308/1c70_vol_EVIDENCE.cpp, 177 of 177;
work/r308/8e20_vol_EVIDENCE.c, 97 of 97). The volatile acts only as a sched1/sched2 barrier, which
the rules reject as barrier pinning, so both stay open at their non-volatile counts (8 and 2).
Owner policy question: accepting asm volatile as a memory-intrinsic qualifier would add these two
matches.

D218 (ruling): 004AA168 (tracker row, no file here) scored 22 of 27 only with __asm__ volatile on its
pextlb/ppacb intrinsics, the same scheduling-barrier class as D212; its clean count is 28 of 27 (true
length, work/r314/best_004AA168_28.c). Same owner policy question.

D448 (ruling): owner policy question. 001CB3A0: the faithful retail status-first sequence with two
never-read local buffers (vendor[9], product[17]) gives a 177-instruction full match (profile
ee-gcc2.96-no-strict-aliasing, no asm; work/r542/cand_001CB3A0_MATCH.cpp, full build with both hashes
identical). It is blocked only by the dead-store rule: the two memcpy + NUL copies are never read.
The file here keeps the 127/165 (139 of 177) clean text.

D549 (ruling): owner policy question. 0057DE48: a strict match requires loading fmt[1] before the NUL test
(retail 0057DE88 lb $a0, 0x1($a1) runs before beqz $t3; gcc 2.96 never hoists a load above the branch). The
lookahead reads one byte past the terminator (UB). A diagnostic copy with it (work/r644/f/diag_UB_d2.cpp, not
adopted) gives memory ops 119 = 119 and aligns the loop head. The safe text work/r644/clean_0057DE48_partial.cpp
(d2) stays a near miss: aligned diff 163, register-blind 62, oracle unaligned 10.

D457 (owner policy question, config): 00583B88 is listed in config/asm_functions.txt as an SDK stub but has
linked source (sync.l + ei intrinsics); it is excluded from totals by design; delisting is an owner/config
decision (would make 30,667/30,877). config is unchanged.

D457 (blocked, gp-sdk): 0057FFB0, the stream callback thread loop (208 bytes since the D456 inventory split),
is the SDK compiler's output (ee-gcc2.9-991111: 0xA0 frame with 16-byte slots like its libstream siblings;
the 2.96 profiles give a 0x50 frame). Around the handler call retail swaps $gp: daddu $s0,$gp / lw $gp,
D_00874D84 / jalr / daddu $gp,$s0. The caller's $gp is never in memory, so save, load and restore are three
single-instruction asm statements (MAX_ASM=2; a $gp register variable is a forbidden pin). Evidence only,
with the policy check bypassed in a work-dir wrapper (work/r552/ev.py): with the three statements and
D_00655EF4 volatile (matched precedent) the natural C reaches 15 of 52; the D_00655F24 reload in the jalr
delay slot also needs a "memory" clobber (a barrier). Not admissible; no near-miss file.

D457 (climb marathon 22, work/r552/marathon22.tsv): 3 seeded climbs over 8 clean texts, every candidate
filtered by memory-op order against retail. Adopted (pure placements, memory order unchanged): 0045DBB8
140 -> 138 (float *pos declared at the top of the loop body) and 003814A0 377 -> 372 (f32 zero = 0.0f
declared with f32 k just before its first use). All other candidates were rejected (signature/prototype
changes, call/store reorders, loads across calls, aliases, constant temps, wrong values).

D458 (upstream sync, PR #251): 00616F24 is excluded from the inventory as a reviewed non-code split
(config/noncode_text_splits.txt), as the D455 audit found; the report is now 30,666 of 30,875 with 209
residuals (work/r553/blocked-audit.tsv). Counts in D457 are true-length: 0045DBB8 138/241 (match.py check
137/240) and 003814A0 372/458 (check 364/450); check compares only the draft's length.

D459 (climb marathon 23, work/r554/marathon23.tsv): 3 seeded climbs over 8 clean texts, memory-order filter
first. Adopted: 003814A0 372 -> 371/458 (check 363/450; s32 slow = 1 declared with the block's other locals,
memory order unchanged). Held, not adopted: 004A8CB8 152/176 only with scale computed at the top of the loop
body, although retail computes it once before the loop (the use-site placement gives 173). All other
candidates rejected (signature changes, packet store/call reorders, unguarded do-while, D420 pair split, aliases).

D460 (ruling): the 004A8CB8 152 loop-top scale placement is rejected (retail computes scale once before
the loop); it stays 153/176. Climb marathon 24 (work/r555/marathon24.tsv), 3 fresh-seed runs over the 8
current clean texts: no adoptable improvement; every lower candidate changed a signature or prototype,
reordered stores or calls, used an unguarded do-while, split the D420 pair or used an inconsistent form.

D461 (strength-reduction / arithmetic-identity sweep, work/r556/sr-sweep.tsv): 85 single-site variants over 8 clean
texts (power-of-two * / % against shifts and masks, float power-of-two division, x + x, * 1, * -1.0f). No adoptable
gain. The only improving sites (004A6788 >> 9 -> / 512: 127; 004A81A8 i & 3 -> i % 4: 598) apply signed division
or modulo to signed operands, are not exact for negatives, and add sign fixups that retail does not have (plain
sra / andi in retail), so the shift and mask forms stay.

D462 (switch / if-else-chain form sweep, work/r557/switch-sweep.tsv): 24 hand-built equivalent variants over the
5 drafts with a switch or else-if (003814A0, 004AB6D8, 004C7B38, 00580CD8, 004C5EC0; the other 3 have none).
No gain: switch -> if/else-if chains, numeric case order and dropping redundant labels are worse; default
position, a final break and else-if nesting are code-identical.

D463 (climb marathon 25, work/r558/marathon25.tsv): 3 seeded runs, scored and blind, on 00450310, 004A6AF8,
004A6538, 00556F30, 004A5418, 0011A2D8, 0049BE10, 00519080. No adoptable gain: every improving candidate reordered
stores or calls, changed a signature, added a constant temp, or aliased one Pair block of four (004A6538).

D464 (if-assign / ternary form sweep, work/r559/ifassign-sweep.tsv): 21 equivalent variants over 5 drafts
(003B8530, 003C1430, 0045DBB8, 004A6788, 0055D890; 004A3308, 004A3498 and 004A5688 have no conditional assignment).
No gain: if/else <-> ternary, x = c ? a : x, the chained clamp ternary and assignment-in-condition are equal or worse
(0045DBB8 j/k forms 148-188; 0055D890 clamp 261).

D465 (climb marathon 26, work/r560/marathon26.tsv): 3 seeded runs, scored and blind, on 004A0F68, 004A3308,
003FFD10, 004A3498, 0055D890, 004A6788, 003B8EA0, 004A5688. No adoptable gain: every improving candidate reordered
stores, calls or packet writes, reused or aliased a local, or used a contrived expression. 0055D890: retail stores
levelDirty after both levels, so the climb's early levelDirty store (106) contradicts retail.

D466 (donor/twin scan, work/r561/twin-scan.tsv): source-shape scan of the 69 'other' residual drafts against
28,216 matched function bodies. 004A6AF8 61 -> 60/87 (work/r561/clean_004A6AF8_60.cpp, pending ruling): retail stores
the p+8, p+12 and p+14 word pairs through materialised base pointers (offsets 0/4), the shape of an inlined helper
as in the matched sibling 004A6140, so a set2(u32 *d, lo, hi) inline helper is used for all three pairs; fl stays a
direct store, as in retail. 00508488: the matched twin 00508618 stores h30 last, giving the upstream 6/100 order
that D372 rejected; recorded as a policy question, not adopted. No other transferable idiom.
D466 RULINGS: 004A6AF8 60/87 ACCEPTED. 00508488 twin-order form ACCEPTED as matched-sibling precedent (not a
searched order): near_misses/func_00508488.cpp now stores h32, w34, h30 like func_00508618; 14 -> 6 of 100.

D467 (climb marathon 27, work/r562/marathon27.tsv): 3 seeded runs on 003E8790, 00403260, 004992F8, 004A6AF8,
00508488, 004A6538, 004A7FA8, 004A3308. No adoptable gain. 00508488: putting D_0064A2E0 = arg2 before D_0064A2FC (the
matched twin 00508618's statement order) gives 5 of 100 with retail memory order unchanged; held for a ruling
(r562/cand_00508488_5_twin_arg2_first.cpp). The rest is certified scheduling that would need lines the twin lacks.
D467 RULING: 00508488 5 of 100 ACCEPTED (twin statement order); near_misses/func_00508488.cpp updated.

D468 (inline-helper / repeated-sequence sweep, work/r563/helper-sweep.tsv): new helpers for repeated runs
gave no gain (004A3308, 004A6788, 004A81A8 equal; 004C5EC0, 004C7B38, 0055D890 worse). Inlining existing helpers
back: 0038E7F8 306 -> 235 of 512 (work/r563/clean_0038E7F8_235.cpp, pending ruling) with the copyf/scalef helpers
written as plain element assignments at all uses. Retail reads these rows with direct field offsets, not
per-copy base pointers. set4 stays a helper.
D468 RULING: 0038E7F8 235/512 ACCEPTED (work/r563/clean_0038E7F8_235.cpp).

D469 (inline-helper sweep 2, work/r564/helper-sweep2.tsv): 003814A0, 0045DBB8, 004AB930, 00579F38, 0053D7F8,
004A30B0, 00409B68, 00516B40. No gain. New helpers and inline-backs were equal (003814A0 call wrappers, 004A30B0
put2, 0053D7F8 finish/swap16) or worse (0045DBB8 project, 00579F38 unions, 00409B68 Vector4::set 270/326).

D470 (inline-helper sweep 3, work/r565/helper-sweep3.tsv): 003E8790, 00216988, 004AAAF0, 001CD5F8, 004A4DE0,
004AA168, 004522D8, 003B8530. No gain. 003E8790 with distance() written out scores 9 but drops retail's pl.a load
through &pl (memord 1 block), so it is rejected and stays 11. Other variants were equal or worse.
D470 RULING: the 003E8790 distance() inline-back is REJECTED; the helper stays (11).

D471 (inline-helper sweep 4, work/r566/helper-sweep4.tsv): 004A5418, 0011A2D8, 0049BE10, 003FFD10, 004A3498,
00519080, 004A5688, 004C5EC0. No gain. 004A3498 with set32/set64 written out scores 85-89, but retail stores those
Quads through a materialised base (the inlined-helper signature), so it is rejected and stays 94. The macro-free
004A5418 form (direct putq calls instead of PUSHQ) ties at 79 with an identical memory sequence and is held for a
ruling. Other variants were equal or worse.
D471 RULING: keep the PUSHQ form for 004A5418 (79); the plain variant is noted in the tracker only.

D472 (climb marathon 28, work/r567/marathon28.tsv): 0038E7F8 235 -> 234/512 through an equivalent if/else inversion
that puts the branches in retail's layout (mismatched memory ops 50 -> 19), pending review. 00508488 reaches a strict
MATCH by placing D_0064A22C = cfg.h2 directly before the cfg.b0 test. That has only analogous twin support (func_00508618
has no D_0064A244 = 1 statement), so it is held for a ruling and not merged. Every other arm was rejected (store/call
moves, aliases, prototype changes, do-while).
D472 RULINGS: 00508488 MATCH ACCEPTED (matched-twin shape: cfg.h2 stored last, directly before the cfg.b0 test)
and 0038E7F8 234/512 ACCEPTED.

D473 (upstream sync 6f268afdc, PRs #253-#265): upstream matched 00424F18, 00450310, 004A3498, 004A7FA8, 004A6290,
0049B540, 0049B850, 004C4218, 003905B0, 00498B28, 004A4F48 and 004A4DE0, so their near-miss files and rows are
removed. Upstream also updated 0036E4B8 (3/294) and 004AAAF0 (8/161), and those rows follow upstream. 00508488 is
now in src/network/unit_00494578 as a match. 196 residuals remain.

D474 (loop-invariant hoist/sink sweep, work/r569/loopinv-sweep.tsv): 004C7B38, 004C5EC0, 004A81A8, 0055D890,
004A6788, 003C1430, 0038E7F8, 003814A0. No gain. Hoists or sinks were equal (004A81A8, which the compiler already
hoists; 004A6788 du from iu0) or worse. 0038E7F8: retail stores self->n once and never reloads it, but every local-bound
form is much worse (289-311). 003814A0, 003C1430 and 0055D890 have no loops.

D475 (common-subexpression local sweep, work/r570/cse-local-sweep.tsv): no gain. Locals were equal
(004C7B38 flags, 0038E7F8 Dst *d) or worse (0055D890 clamp/speed/target, 004C5EC0 pool tail). The other repeats sit across
stores or calls, or are a rejected steering form (003C1430 vx/vy/vz).

D476 (struct-copy sweep, work/r571/structcopy-sweep.tsv): no gain. Only 0038E7F8 has complete aggregate
copies. V4 struct copies score 283 because retail copies each element with lwc1/swc1. A member-by-member Entry swap
scores 332 because retail copies the struct with ldl/sdl. Both of the current forms follow retail.

D477 (comparison-bound sweep, work/r572/bound-sweep.tsv): no gain. The 6 integer-constant comparison sites
(003E8790 x2, 003FFD10 x2, 004A0F68, 004992F8) were equal, since GCC canonicalises the bound, or worse (004992F8 28).
The other four drafts have no such comparison.

D478 (climb marathon 29, work/r573/marathon29.tsv): 003B8530, 0045DBB8, 004C5EC0, 004A81A8, 00580CD8, 003B8EA0,
003FFD10, 00519080. No adoptable gain. The largest drops broke the policy or the semantics: 004C5EC0 167 removes the
reset of cur before the main loop, 00580CD8 56 uses a do-while, 003FFD10 71 reorders calls, and 0045DBB8 119 changes the
return type. 00519080 90 only permutes table stores.

D479 (climb marathon 30, work/r574/marathon30.tsv): 004AB930, 00579F38, 0053D7F8, 004A30B0, 00409B68, 003814A0,
004A3308, 0055D890. No adoptable gain. 00579F38 31 compares against the moving dst (wrong), 004AB930 15 moves the
VIF1_STAT store, 0055D890 104 is the D465-rejected early levelDirty store, and 003814A0 318 moves calls. The rest add
aliases, casts or prototype changes.

D480 (stacking sweeps 2, work/r575/stacking-sweeps2.tsv): the 13 sweeps plus the bound sweep on 0038E7F8 234, 004A6AF8 60,
003814A0 371, 0045DBB8 138, 00516B40 235, 003C1430 132, 004A8CB8 153, 004C7B38 172. No adoptable gain. 00516B40 173 reads
r->len before the null check, and 181 loads rec->size before gs->sub.top (retail loads top first). 0045DBB8 123 changes the
return type, and its and-swap tests c2 first (retail tests c1 first). 004C7B38 164 is a do-while that runs once more.
The rest reorder header stores, move calls or locals, or change types.

D481 (for-loop form sweep, work/r576/forloop-sweep.tsv): ++i / i += 1, init in or out of the for header, comma-increment
order, increment at the body end, for-init declarations and a while -> for list walk, on 004C7B38, 0038E7F8, 004C5EC0,
004A81A8 and 004A0F68. Every variant ties its base, except 004A81A8 for (s64 i = 0; ...), which is worse (600): GCC
normalizes these forms. 004A6788, 004A3308 and 004A5688 have no for loops.

D482 (climb marathon 31, work/r577/marathon31.tsv): 003E8790, 00403260, 004992F8, 004A0F68, 004A6538, 004A5418,
0011A2D8, 0049BE10. No adoptable gain. 003E8790, 00403260, 004992F8 and 004A5418 found no improving arm. 0049BE10 71
stores s->cursor before the last emit calls update p (wrong). 0011A2D8 33, 004A6538 44 and 004A0F68 48 add aliases,
casts or prototype changes.

D483 (De Morgan / compound-condition sweep, work/r578/logic-sweep.tsv): the 6 compound conditions in 0045DBB8, 003C1430,
0038E7F8, 004C7B38 and 0055D890, rewritten by De Morgan with the same comparisons and operand order, plus the all-sites
zero-test spelling. Every variant ties its base. 003814A0, 004A6788 and 004A5688 have no compound conditions.

D484 (bit regrouping sweep, work/r579/bit-sweep.tsv): exact rewrites on unsigned or non-negative operands in 004A3308,
004A81A8, 004C7B38 and 003814A0 (mask-first or shift-first extraction, page masks as shifts, ~ mask spelling, inlined
helper). All equal or worse: 004A3308 97-98, 004A81A8 599-604, 004C7B38 176. 0055D890, 004A6788 and 0038E7F8 only shift
signed values, and 0045DBB8 has no bit expressions.

D485 (aggregate-initializer sweep, work/r580/initlist-sweep.tsv): only 0045DBB8 has a local aggregate initialized
member by member (Vec d in 3 branches). Vec d = { ... } in all 3 branches ties at 138; the first two only gives 158. The
other drafts fill their aggregates through calls or pointers, and none has a brace initializer to expand.

D486 (climb marathon 32, work/r581/marathon32.tsv): 00519080, 00580CD8, 004A0F68, 004A6538, 003E8790, 00403260,
004992F8, 003B8EA0. No adoptable gain. 00519080 89 only permutes table stores. 00580CD8 81 moves a call and breaks the
delay loop. 003E8790 10 changes a prototype, adds aliases and moves a VU macro. The rest add casts, aliases or prototype
changes, or found nothing.

D487 (donor/twin scan round 2, work/r582/twin-scan2.tsv): source-shape scan of the 61 residual drafts against
15,281 matched bodies (repo-wide and same unit). The real same-unit twins were transfer-tested:
- 004992F8: donor 00498F18's for loop in C++ scores 20/25.
- 004A0F68: donor 004A21F0's list idioms score 50-51; consistent p->chan access scores 114.
No gain. The other close pairs are generic in shape or were already ruled (00423DD8 D343, 004AB930 D441, 004DEDC8
D32/D69, 004AB9C0 retail order).

D488 (MMIO access-form sweep, work/r583/mmio-sweep.tsv): only 004AB930 accesses device registers. Its access sequence
already equals retail. Register #define macros at all 4 DMA sites score 42 (worse). A volatile Dma * pointer ties at 29.
The other 7 drafts only write tag constants into RAM packets.

D489 (climb marathon 33, work/r584/marathon33.tsv): 0045DBB8, 004A6AF8, 004A3308, 003FFD10, 004A5418, 0011A2D8,
0049BE10, 0055D890. No adoptable gain. 004A6AF8 53 scatters the header stores as p[2], p[3], p[0], p[1] (placement
artifact). 0049BE10 71 and 0055D890 104 repeat the rejected early cursor and levelDirty stores. The rest add aliases,
casts or prototype changes.

D490 (branch factoring sweep, work/r585/branch-factor-sweep.tsv): only 0045DBB8 has arms with an identical shared
tail (pos += d; func_0045C7E8). Factoring it after the join with a named bool scores 198 (worse; retail duplicates
the tail). 0055D890's shared levelDirty store sits mid-arm in retail. The other drafts' arms share nothing.

D491 (address/field-access sweep, work/r586/addrsweep.tsv): 00516B40 is the only draft with extern-global field access.
Writing D_00854038.sub.x directly at every site, as retail rematerializes the address, with rec computed after the
func_0051B8A8 call, gives a memory-op sequence identical to retail but 237 instructions (base 235). It is kept as
work/r586/v/00516B40_direct_recafter.c and not adopted. 0045DBB8's typed Seg view of its I()/F() offsets ties at 138.
The other drafts have no global accesses.

D492 (climb marathon 34, work/r587/marathon34.tsv): 003B8530, 004A3308, 003FFD10, 00519080, 00580CD8, 003B8EA0,
004A5688, 0055D890. No adoptable gain. 00580CD8 50 uses constant temps, moves a store, rewrites a delay loop and drops a
memory op. 00519080 92 only permutes table stores. 003FFD10 90 moves a call. The rest add aliases, casts, prototype
changes or the early levelDirty store.

D493 (declaration-order sweep, work/r588/declorder-sweep.tsv): 231 permutations of pure, independent local
declaration runs and 123 moves of a declaration+initializer across call-free, non-aliasing statements, over 003E8790,
00403260, 004992F8, 004A0F68, 004A6538, 004A3308, 003FFD10 and 0055D890. Nothing scores below its base; declaration order
is not the lever for these residuals.

D494 (climb marathon 35, work/r589/marathon35.tsv): 004C5EC0, 004A81A8, 0038E7F8, 0045DBB8, 003814A0, 00516B40,
00409B68, 004A6AF8. No adoptable gain. 00409B68 215 comes only from storing pos.y before pos.x, but retail stores x/y/z
in order. 004A6AF8 53 repeats the header-store placement artifact. 004C5EC0 191 adds a prototype change and do-while
rewrites. The rest change signatures or prototypes, add aliases, or move calls and stores.

D495 (pure-statement order sweep, work/r590/purestmt-sweep.tsv): 50 orders of independent pure local assignment
runs, including consistent repeated-idiom combos, over the same 8 drafts as D493. Only 003E8790, 00403260, 003FFD10 and
0055D890 have such runs. Nothing scores below its base.

D496 (return-temp / final-local sweep, work/r591/ret-temp-sweep.tsv): there are few real return temps. Folding
single-use locals into the final stores is worse: 004A3308 ofx/ofy 95, 004A6538 prim/rgba 55-58 and 0055D890 word 113.
All of these move loads past stores. 0055D890 volume-chain variants are 107 or 251, and helper return expansions are equal.

D497 (climb marathon 36, work/r592/marathon36.tsv): 003E8790, 00403260, 004992F8, 004A0F68, 004A6538, 004A5418,
0011A2D8, 0049BE10. No adoptable gain. 003E8790 10 comes only from moving VU_MADDAZ after the result is read, which
changes the computation. Its int prototypes contradict the callees' matched void definitions. 004A0F68 49 needs a
*(&lvalue) spelling (the natural form is 63). 0011A2D8 47 advances the list iterator before the body. 0049BE10 71 is
the early cursor store again. 004A6538 44 adds pointer aliases.

D498 (climb marathon 37, work/r593/marathon37.tsv): 004C7B38, 003C1430, 004A8CB8, 004A3308, 003FFD10, 0055D890,
003B8530, 003B8EA0. No adoptable gain. 004C7B38 164 turns while (n--) into a do-while, which changes behaviour.
004A8CB8 143/144 and 004A3308 87 move packet header stores. 003FFD10 92 adds a bare scope block. 003C1430 123-129 moves
loads and stores. The rest add aliases, casts or prototype changes.

D499 (climb marathon 38, work/r594/marathon38.tsv): 004AB930, 00579F38, 0053D7F8, 004A30B0, 00409B68, 003814A0,
0045DBB8, 0038E7F8. No adoptable gain. The 00579F38 47 arms keep memory order identical to retail but move src++ before
c = src[0] ^ ..., which reads the wrong byte. Their other pieces alone are 54/55. 004AB930 15-22 reorders VIF1_STAT/GS_BUSDIR
writes. 00409B68 151 repeats the pos.y-first store and reads an uninitialized area.

D500 (oracle-aim round 2, work/r595/oracle-aim2.tsv): only 004A6AF8 has a certificate that names sites, and its five
59 variants rotate the packet header stores. 00516B40 232 wraps the body in if (out != 0) instead of the first early
return. It is equivalent with unchanged memory order, but inconsistent with the sibling guards. It is not adopted and is
raised as a policy question (work/r595/00516B40_firstguard_wrap_232.c).
Ruling: rejected as an inconsistent one-off guard inversion. 00516B40 stays at 235.

D501 (oracle-aim round 3, work/r596/oracle-aim3.tsv): only 00519080 is certified across passes (40 + 25 decisions),
and its 94/95 variants permute the table stores. Every other improving variant breaks a rule:
- 00580CD8 129 holds -1 in a constant temp.
- 004C5EC0 274 drops the src_text copy, so the later free gets an advanced pointer.
- 004A81A8 598 makes func_004A9170 return void, but its matched definition returns int.
- 003B8EA0 165 moves a call above loads.
- 004A5688 157-161 moves stores and calls, or breaks the pop/use pairing.

D502 (oracle-aim round 4, work/r597/oracle-aim4.tsv): of the eight, only 0011A2D8 improves, and its 47/56 move the
list-head load above the sorting call or advance the iterator early.
003E8790 is 2 register decisions from the original, but two dependences in its loops block the original's order.
Its natural for/while loop forms score 54-56. The goto-rotated loop is what keeps it at 11.

D503 (certificate-driven rework, work/r598/cert-driven.tsv), no gain on any of the three:
- 003E8790: its 11 rows are the e->flags lbu placement plus a kind/&pl $s1/$s4 swap. Every placement of the read is
  11-18, and the swap is fixed by the retail store order.
- 00403260: dt * *func_00386468(...) is 17.
- 0011A2D8: six loop shapes all stay at 89. None keeps the fp->p60 reload in the latch the way retail does.

D504 (climb marathon 39, work/r599/marathon39.tsv): 0010D080, 0052B6A0, 00548E20, 00423DD8, 005654E0, 004B2CF8,
00548A80, 005786F0. No arm gets below its start in three seeded runs; all are equal or worse. 0052B6A0 and 00548A80
remain certified by allocation at distance 1.

D505 (permuter pass, work/r600/permuter-pass.tsv): decomp-permuter ran 540 s each on the 5 C-parseable drafts
(0052B6A0, 00548E20, 004B2CF8, 005654E0, 005786F0), 84k-291k iterations each, with no match. Its best outputs are worse at true
length (005654E0 5, 005786F0 37). 0010D080 (structors), 00423DD8 and 00548A80 (references) are not C, so they were not run.

D506 (permuter pass 2, work/r601/permuter-pass2.tsv): decomp-permuter ran 540 s each on 003E8790, 004992F8,
004A0F68, 004A6538, 004A5418 and 0011A2D8, with no match. Four best outputs score below base at true length, and all
four are rejected on screening:
- 003E8790 8: u128 loses mode(TI), which is type-unfaithful, and edges is merged into kind (the D191 reuse form, 5 on its own).
- 004992F8 6: l->items is read before the null test, plus a single-use alias and a constant temp (the temp alone gives 17).
- 004A6538 24 and 0011A2D8 12: do { } while (0) blocks plus single-use aliases.
004A0F68 and 004A5418 get worse. 0049BE10 (throw()) and 0055D890 (template) are not C, so they were not run.

D507 (upstream sync, 38034e349): upstream matched 005654E0, 004B2CF8, 0055D890, 004A81A8, 001C9468, 00560778
(as part of func_00560770), 00471170 and 0057CF10; their rows and near-miss files are gone. Upstream's 004A81A8 uses
do { } while (0) SET64 macros and 001C9468 uses volatile Printer fields; both are flagged for owner awareness. Upstream
also updated these near misses:
- 001CB3A0: now 177 identical with the two never-read strings, not accepted (D448).
- 004522D8: now 13 with do-while VU macros; the fork's strict count stays 29.
- 003C1430: added at 38, not yet reviewed under fork policy; the fork's strict count stays 132 (D420).
- 001024A8: added at 24; the fork's strict count stays 20.

D508 (review of the upstream near misses, work/r603/nearmiss-review.tsv):
- 003C1430: upstream's 38 is adopted (was 132). It is natural and faithful, with memory ops 55/55.
- 004522D8: upstream's text with its two do-while macros written as static inline helpers is adopted at 16
  (was 29); its memory ops are identical to retail.
- 001024A8 stays 20, and 001CB3A0 stays 139 (D448 owner question).
Climb marathon 40 (work/r603/marathon40.tsv) found no adoptable arm. The improving arms need an asm/store move
(003E8790 9), a contrived *(&...) (004A0F68 49), a header-store rotation with aliases (004A6538 44), n++ before
its use (0011A2D8 40) or a first-guard wrap (0049BE10 71).

D509 (oracle aim round 5, work/r604/oracle-aim5.tsv) on 003C1430, 004522D8, 001024A8, 00548E20, 0052B6A0, 00423DD8,
005786F0 and 00548A80: no aimed, mined or blind variant and no targeted hand rewrite goes below its start.
- 004522D8 is certified at 6 decisions. Moving the wheel reference or the screen local, or passing it to the helpers by
  reference, stays at 16 or gets worse; a pointer gives 29.
- 003C1430: the original has one more mul.s in the rebound else branch, which this source does not compute; in-branch
  rebound forms change memory ops (61-72).

D510 (climb marathon 41, work/r605/marathon41.tsv): no adoptable arm.
- 003C1430: every run reaches 25, and the whole gain is ax alone inlined or moved while ay and az stay named. That
  is an asymmetric one-off form; treating the whole triple the same way gives 38.
- 001024A8: 19 needs single-use aliases and reorders the out[] stores against retail.
- The other six stay at their start.

D511 (permuter pass 3, work/r606/permuter-pass3.tsv): 540 s each, with no match. Four best outputs score below base,
and all four are rejected:
- 00119F28 4: a constant temp new_var = 2 for both func_00430A58 calls.
- 003E8790 8: u128 without mode(TI), plus a dead store kind = edges = ....
- 004A6538 43: a constant temp, a do-while, an alias and mixed access.
- 0011A2D8 12: a do-while plus aliases.
001024A8, 00549258, 004992F8 and 004A0F68 get no gain.

D512 (climb marathon 42, work/r607/marathon42.tsv): no adoptable arm.
- 003E8790 8 moves VU_MADDAZ after VU_MADDW, which changes the computation, and reorders the q[3] stores.
- The other seven stay at their start.
- 004AAAF0: the current text (8) uses a do { } while (0) LIST_REMOVE macro from an earlier upstream sync (087f7a1e9).
  That is a rejected form; the fork's strict count stays 13 with the static inline helpers.

D513 (climb marathon 43, work/r608/marathon43.tsv): no adoptable arm. The improving arms repeat rejected classes:
- 004A0F68 49: the *(&...) spelling.
- 004A6538 44/46: pointer aliases, a tag rotation and a signature change.
- 0011A2D8 47-70: n++ before its use, it = it->next at the loop top, and aliases.
- 0049BE10 71: a first-guard wrap and an early cursor store.

D514 (upstream sync f18a3a7b2, ruling B): 004B86B8 is demoted from src to upstream's research near miss. Its
77/77 form needs a plain int count, while the matched sibling 004B87F0 declares the same Group field volatile, and
neither consistent qualifier keeps both matched (33/78, 70/99). 004B87F0 and 002A7FE0 now use upstream's typed
sources. Policy note for the owner: 004B87F0's volatile int count is a retail-match qualifier, not MMIO/flag
semantics.

D515 (qualifier rework, work/r610/qualifier-rework.tsv): no coherent count qualifier exists.
- 004B87F0 with a plain int count is at best 6/101 (a cached count reloaded at the latch), one register decision
  short; the direct form is 72.
- 004B86B8 with a volatile count is 33/77 in every shape. Retail re-reads count on the continue path (the loop test
  duplicated), and gcc does not duplicate a volatile read.
This is codegen evidence for the D514 demotion.

D516 (climb marathon 44, work/r611/marathon44.tsv): no adoptable arm.
- 003C1430 25: every run gets there through the rejected ax-alone inline (D510).
- 004A0F68 49: the *(&...) spelling.
- The other six stay at their start.

D517 (climb marathon 45, work/r612/marathon45.tsv): no adoptable arm. Every gain is a rejected lever:
- 003E8790 8/9: an asm move plus an alias, or a constant temp.
- 004A0F68 49: the *(&...) spelling.
- 004A6538 44: Pair* aliases plus a changed return type.
- 0011A2D8 47: the loop-top advance, which drops a memory op.
- 0049BE10 71: the first-guard wrap plus an early cursor store.
- 00403260, 004992F8 and 001024A8 stay at their start.

D518 (climb marathon 46, work/r613/marathon46.tsv): no adoptable arm.
- 004AA168 16: a split alpha mask that changes the stored value.
- 004A3308 84: an alias, a type change and moved stores.
- 004A5688 145: call reorders plus a signature change.
- 003B8EA0 163: a swapped allocation-call order.
- 004AB9C0, 001CD5F8, 004AAAF0 and 004A5418 stay at their start.

D519 (climb marathon 47, work/r614/marathon47.tsv): no adoptable arm.
- 003E8790 9: a signature change, an alias and an asm move.
- 004A0F68 49: the *(&...) spelling.
- 004A6538 44: aliases plus a signature change.
- 0011A2D8 47: the loop-top advance or an early n++, plus a signature change and an alias; drops a memory op.
- 0049BE10 71: the first-guard wrap plus an early cursor store.
- 00403260, 004992F8 and 004A5418 stay at their start.

D520 (climb marathon 48, rotated set, work/r615/marathon48.tsv): no adoptable arm. Every gain is a rejected lever:
- 004C5EC0 223: an added memory op.
- 0038E7F8 232: more out-of-order memory ops.
- 00409B68 190: two added memory ops plus aliases.
- 003814A0 322: dropped memory ops.
- 0045DBB8 119: a signature change plus call/store reorders.
- 00516B40 163: swapped call arguments plus a signature change.
- 004AB930 15: tag/VIF1_STAT store reorder.
- 00579F38 31: a value-unfaithful loop test plus a load across a store.

D521 (climb marathon 49, rotated set, work/r616/marathon49.tsv): no adoptable arm.
- 003C1430 25/27: ax-alone, or an operand swap plus a moved call.
- 001024A8 19: aliases that reorder the out stores.
- 004AA168 16: the split mask.
- 004A3308 84: an alias plus type changes.
- 003B8530 127: two added memory ops.
- 003B8EA0 156: a signature change plus the call swap.
- 004522D8 and 004AB9C0 stay at their start.

D522 (fresh rewrites guided by the retail asm, work/r617/scratch-rewrites.tsv): one gain.
- 003C1430 38 -> 36: the friction product is written t->friction * (e + e) * vn. Memory ops stay 55/55 and the
  out-of-order blocks drop from 4 to 2.
- 004992F8: no natural loop gives retail's separate byte-offset counter.
- 004A0F68: a single-view draft is far worse.
- 004A6538: the int view is equal; the float view is type-unfaithful.
- 004522D8, 003E8790, 00403260 and 001024A8: no fresh form beats the current text.

D523 (fresh rewrites round 2, work/r618/scratch-rewrites2.tsv): no gain.
- 004AA168: the xor-merge 19 is an alignment artifact, and pextlb still floats above the color store.
- 001CD5F8: neither the certified operand order nor the existing SlotId bitfield (41) helps.
- 004AAAF0: an appendFree >= 0 test gives 28.
- 004A30B0: profile sweep and cursor/array writers give 93-96.
- 0053D7F8: finish() code-first gives 86.
- 004AB9C0: stays 15.
- 003B8530 and 004A5688: oracle review only.

D524 (fresh rewrites round 3, work/r619/scratch-rewrites3.tsv): no gain.
- 004AB930 29: the oracle certifies 8 decisions; the only 28 swaps MMIO writes (rejected).
- 00579F38 53: increment placements; the 47 is the retracted load-across-store.
- 004C5EC0 275: the tail loop forms give 281.
- 0045DBB8, 00516B40, 0038E7F8, 00409B68 and 003814A0: oracle review only (241-512 instructions, structural).

D525 (profile/mode sweep round 2, work/r620/profile-sweep2.tsv): no profile or language mode beats the current
one for 003C1430, 004522D8, 001024A8, 003E8790, 00403260, 004992F8, 004A0F68 or 004A6538. The sweep covered 22
profiles (nosched1 excluded), plus C++ mode for the C draft 004992F8. The gcc 2.9 profiles do not compile
00403260.

D526 (fresh rewrites round 4, work/r621/scratch-rewrites4.tsv): no gain.
- 004BDF68 5: five spellings of the row+1 address all give 5; a shared slot index gives 68.
- 004A3308 88: all 24 orders of the scissor divides and all 22 profiles give 88 or worse (retail uses div1).
- 004A5418 79: final mask push forms; the value store drops the stack spill (rejected).
- 004A6AF8, 004A6788, 00580CD8, 00519080 and 004C7B38: oracle review only.

D527 (fresh rewrites round 5, work/r622/scratch-rewrites5.tsv): no score gain.
- 003D03E0 6: one certified register decision; every operator-= form gives 6.
- 0045D0E0 10: retail reloads vel.x after the vel.y store; every rewrite changes the memory-op count.
- 004A8CB8 153: the 1/255 factor is 0x1.0101p-8f in retail (draft 0x1.010102p-8f); value fixed, still 153.
- 0045DBB8 138: plain literals instead of the zero/one locals give 228.
- 00516B40, 004C5EC0, 0038E7F8 and 00409B68: D524 oracle review carried.

D528 ruling: the 0045DBB8 zero/one locals are accepted as evidence-supported named constants, not a
constant-temp form (retail keeps 0.0f/1.0f in f23/f28; literals give 228). The 138 text stays clean.

D528 (fresh rewrites round 6, work/r623/scratch-rewrites6.tsv): no gain.
- 003E8790 11: e->flags read placements give 13-15.
- 00403260 16: register-only (s7/fp).
- 003B8530 140: structural fade/test region (retail spill and extra mul.s against a second noTest load).
- 003814A0, 004C5EC0, 0038E7F8, 00409B68 and 00516B40: D524 oracle review carried.

D529 (stacking sweeps pass 3, work/r624/stacking-sweeps3.tsv): no adoptable gain on any of the 8.
- 003C1430: 24 by moving ax alone (asymmetric); consistent forms stay 36.
- 004A8CB8: 151 reorders packet entries (semantic change); 152 is a loop-invariant moved into the loop.
- 004AA168: 20-26 reorder the two stores.
- 001CD5F8: 13 with short v (adds a truncation retail does not have).
- 0053D7F8: 52 loads across the same() call.
- 0045D0E0, 003D03E0 and 004AB9C0: 0 improving.

D530 (stacking sweeps pass 4, work/r625/stacking-sweeps4.tsv):
- 004A5688 162 -> 161 (clean; work/r625/clean_004A5688_161.cpp): flags |= 0x80008 now follows the d188 copy
  in the mask & 2 block, which puts the flags load/store where retail has it. Stacked sweeps found nothing
  further that is clean.
- 003B8530 140, 00409B68 219 and 004C5EC0 275: every improving hit rejected (semantic changes, a load across
  a call, store reorders, aliases, or an added memory op).
- 0045DBB8, 00516B40, 0038E7F8 and 003814A0: texts unchanged since the D480 pass 2, so its results stand.

D531 (stacking sweeps pass 5, work/r626/stacking-sweeps5.tsv): no adoptable gain.
- 004A3308: the 87s move the p[1]/p[3] header stores against retail order (p[0], p[2], p[3], p[1]).
- 004A6788: the 123 makes u/nu long with no 64-bit retail evidence (type steering); narrowings truncate.
- 004A5688 (new 161 text), 004A5418, 004BDF68 and 0049CC48: 0 improving.
- 004A6AF8 and 004C7B38: texts unchanged since the D480 pass 2.

D532 (full fresh rewrites round 7, work/r627/scratch-rewrites7.tsv):
- 00516B40 235 -> 93 (clean; work/r627/clean_00516B40_93.c), memory order equal to retail. The fresh draft
  reaches the manager state directly as D_00854038.sub, uses one argument guard, computes rec after the
  range lookup, and loops on r->len with an inner if (slot < 0x1000) block.
- 003B8530 stays 140: VU helpers add memory ops; visibility forms tie.
- 003E8790 stays 11: for loops give 244.
- 00403260 stays 16: flag-block forms tie.

D533 (full fresh rewrites round 8, work/r628/scratch-rewrites8.tsv): no gain.
- 003B8EA0 166: per-corner put() forms tie; retail reloads the VU-out floats at every use (volatile-only, D92).
- 004C7B38 172: inline rank/adj helpers 252.
- 004A5688 161: pop helpers 231 (drop a reload).
- 004A5418 79: the remainder is register allocation.
- 00409B68 219: Unit/LightDef locals 377.
- 004C5EC0, 0038E7F8 and 003814A0: not attempted (450-556 instructions).

D534 (deep push on 00516B40, work/r629/516b40-93-deep.tsv and marathon50.tsv):
- 00516B40 93 -> 79 (clean; work/r629/clean_00516B40_79.c). The manager is read before the argument guard
  (80) and the slot is written slot = i + r->start (79); memory order is still equal to retail.
- Marathon 50 (3 seeds) on 00516B40, 004A5688 and 003C1430 found only rejected forms (constant temps,
  call reorders, aliases, the ax-alone inline).

D535 (full fresh rewrites round 9, work/r630/scratch-rewrites9.tsv):
- 004C5EC0 275 -> 213 (clean; func_004C5EC0.c updated). The first-loose test is restored: retail tests
  first_loose before storing it, so the duplicate scan starts at the first loose entry. Length is now 558 = 558,
  memory equal, oracle-certified up to register allocation.
- 003814A0 371 -> 370 (clean, work/r630/clean_003814A0_370.cpp): sclv scales x, y, z.
- 0038E7F8 stays 234: retail-shaped branch/copy/index forms grow the code (510-536 instructions).
- 003E8790 11 and 00403260 16: oracle order/register remainders only.

D536 (stacking sweeps pass 6 and marathon 51, work/r631/stacking-sweeps6.tsv and marathon51.tsv): no gain.
- 004C5EC0 213: allsites/climb 177 drops the prev = 0 reset before the second walk (semantic change).
- 003814A0 370: best hits reorder calls/stores or drop a reload.
- 00516B40 79 and 003C1430 36: the known kc / ax-inline forms again.

D537 (full fresh rewrites round 10, work/r632/scratch-rewrites10.tsv): no gain.
- 0036E4B8: func_0036E4B8.cpp was 3/294 at true length, one register decision (limit in $f0 vs $f1);
  it matched in D538.
- 0058B8E8: a fresh plain-loop draft (no goto, no mask locals) is length-exact but scores 112 against the 102 text.
- 003FFD10, 0041E678 and 00580CD8: the memory differences are addressing, scheduling and the volatile-only F1C load.

D538:
- 0036E4B8 MATCH (src/race/unit_00364818/func_0036E4B8.cpp). The torque-sensing and viscous cases share one
  float limit declared with t, which puts both limits in $f1 as in retail.
- 0058B8E8 ruling: the 102 text stays. Its named masks and guarded goto loop are accepted forms.

D539 (marathon 53, work/r634/marathon53.tsv): no gain.
- Only candidate: 0058B8E8 91, with i++ of case 0xFA split from rel++. It is not adopted (asymmetric form);
  a policy question is open.

D540 (work/r635/528ba8-deep.tsv, marathon54.tsv):
- 0058B8E8 91 is rejected (asymmetric split of the paired increments); the 102 text stays.
- 00528BA8 stays 157: retail rotates the allocation test to the bottom, which only the rejected for (;;) gives.
- 004DEDC8 247 -> 95 (clean, work/r635/clean_004DEDC8_95.cpp). The verbatim body is compiled as C++ with the
  same throw() declarations as the matched normal_scanLt. What is left is the 4th dispatch table address.

D541 (work/r636/4dedc8-95-deep.tsv, marathon55.tsv):
- The 004DEDC8 95 context is approved. Its siblings are compiled the same way, so it is the natural library context.
- No variation goes below 95: all 22 profiles (gcse off included) and all 128 throw() subsets give 95 or 247.
  Retail hoists the 4th table address in gcse; no context reproduces that.
- 00579E00 stays 50: the only gain is the rejected dst + n loop bound.

D542 (upstream sync with 819d40a10, work/r637/):
- Totals after the sync: 30,726 of 30,872 functions match (146 left).
- Rows and files of the functions upstream matched are removed. The tables are joined by function, keeping
  the fork's strict counts and notes.
- Owner awareness: these new upstream matches use forms the fork rejects (counted as validated upstream):
  - 00528BA8 has a one-pass do { ... } while (0) body with break exits.
  - 001FDE68, 0049D970, 004A03C0 and 004A5688 use multi-statement do-while(0) macros.
  - 0057FFB0 declares two thread-shared globals volatile.

D543 (work/r638/recon.tsv, scratch-rewrites11.tsv):
- Reconciliation:
  - 003F8D70 is matched upstream (DynamicsConductorLicense::LicenseRunTimeJudge): row and file removed.
  - 004AC400 is asm-listed upstream: row kept with a note.
  - Counts corrected: 001024A8 upstream text 14; 003B8EA0 166 clean; 003B8530 140 clean.
- Fresh rewrites of 0010D080, 003EC2B8, 005B94A0, 00336068, 0049FF38, 00216988, 00579E00 and 004A5418 found no
  gain. 003EC2B8 is certified as one register-allocation decision.

D544 (work/r639/blocked-audit.tsv, scratch-rewrites12.tsv):
- The 146 residuals were re-audited under the synced tools/config (asm_policy hardware helpers, the new asm_vu0 and
  asm_hardware entries). Asm counts are unchanged, and no residual is newly on an approved list. Status is unchanged:
  34 admissible, 112 blocked.
- Rewrites of 001024A8, 0045D0E0, 004AB930, 00579F38 and 004A0F68 found no gain. 004AB930 is certified as
  8 register and scheduler decisions.

D545 (work/r640/scratch-rewrites13.tsv):
- 004A6AF8 60 -> 59 (clean, work/r640/clean_004A6AF8_59.cpp). The draft now writes the packet entries through a
  cursor.
- 0057DE48 is reclassified as C-expressible. Its lq/sq pairs are compiler caller-save spills around calls, and
  break 0,7 is the divide-by-zero trap after div. It needs no asm statement; there is no draft yet.
- 004A6788, 004A30B0 and 004A8CB8 found no gain.

D546 (work/r641/0057de48-draft.tsv):
- 004A6AF8 59/87 clean is accepted. The unused set2 helper was removed and the score is unchanged
  (work/r641/clean_004A6AF8_59.cpp).
- 0057DE48 has a first complete draft: 896/930, memory ops 119 = 119, oracle 75 unaligned
  (work/r641/clean_0057DE48_partial.cpp). It is ee-gcc2.96 C++: the sink is a class whose vtable has format() at
  0x10 and put() at 0x18. What remains is register allocation (retail keeps ap in $fp and spills prefix, expch,
  plen and rpad), the order of the %F exponent-bias shifts, the prefix loop's compare, and delay-slot branch choices.

D547 (work/r642/0057de48-draft2.tsv): 0057DE48 aligned diff 528 -> 260 (register-blind 216 -> 91, oracle 75 -> 15
unaligned), work/r642/clean_0057DE48_partial.cpp. The format loop no longer reads past the terminator (ruling). With
one prec reference fewer, ap gets $fp. Retail reuses the integer n and i for the float shift, zeros, exponent, buffer
index and pad, so the draft does too. Every register now matches retail except that n and i are swapped. Still open:
the %F bias constants, the prefix loop's compare, and delay slots.

D548 (work/r643/0057de48-draft3.tsv): 0057DE48 aligned diff 260 -> 162 (register-blind 91 -> 62, oracle 15 -> 12
unaligned), work/r643/clean_0057DE48_partial.cpp. Retail computes the zeros count as prec + 2 (or e + prec + 2) and
subtracts len in a shared tail. Writing it as n = prec + 2; n -= len puts n above i in priority, so n and i now get
retail's registers. Every source form of the %F bias is folded to one 64-bit constant: compiler-blocked without a
constant temp. Still open: the prefix loop's index copy and delay-slot/caller-save placement. Marathon 56
(r643/marathon56.tsv) found nothing clean.

D549 (work/r644/0057de48-draft4.tsv): 0057DE48 is now work/r644/clean_0057DE48_partial.cpp (aligned diff 163,
oracle unaligned 12 -> 10). Declaring the decimal parser throw() removes the EH edge that kept $v0 live, so both
digit tests become retail's beqz. Octal and hex are separate case labels joined by goto, as retail's dispatch shows.
A diagnostic-only copy with retail's fmt[1] lookahead equalises memory ops (119) and aligns the loop head. Retail
loads fmt[1] before the NUL test, which gcc never hoists, so a full match needs the UB pre-read: an owner policy
question.

D550 (work/r645/stacking-sweeps6.tsv): stacking sweeps pass 6. 004A6AF8, 0058B8E8 and 001CB3A0 got all 13 sweeps
plus bound/forsweep/declmove/purestmt/sr. 0045DBB8, 004A8CB8, 003B8530 and 004A30B0 got the 5 extra sweeps only
(their texts are byte-identical to texts already swept). 004DEDC8 was skipped (identical to the D541 swept text).
Every improving variant moves a store across a possibly aliasing load, splits i++/rel++ (D540 rejected), or
reorders a call. No change.

D551 (work/r646/cert-deep2.tsv, marathon57.tsv): fresh drafts aimed at the certified decisions found no natural form.
0010D080's retail shape (sp-relative field stores, copy source through $a2) needs mixed access. 003EC2B8's priority
tie needs a fourth ret reference (return-by-value is identical). 0045D0E0's velocity forms and 00216988's argument
forms changed nothing or made it worse. Marathon 57 lows were all semantic, UB, type or temp forms: 0049FF38 9
reads cfc2 after ctc2, and 003E8790 8 moves VU_MADDAZ after the result read.

D552 (work/r647/scratch-rewrites14.tsv): 004A6788 improves 130 -> 109 clean with the matched sibling 004A3498's
DMA/VIF header idiom (count expression repeated in the test and the tag words, size local, cur = cur + size + 0x10):
retail tests 2n == -5 and adds (n << 5) + 0x60, which only that form gives. The 003B8530 clean text now calls
func_003B8460 with the four parameters of its matched definition (140 unchanged). The near_misses 003B8530 text
without volatile scores 125 but loads through uld/ulw inline asm, which the approved lists do not cover. 004A30B0
is structurally much closer under ee-gcc2.9-O1 (register-blind 46 against 80) but not row by row. Others unchanged.

D553 (work/r648/4a6788-deep.tsv, 4a30b0-o1.tsv, marathon58.tsv): 004A6788 stays 109; every lower sweep or climb text
reorders the strip vertices. The 004A30B0 ee-gcc2.9-O1 lead is rejected. Its unit (0x494578) is ee-gcc 2.96
throughout, sibling 004A3498 matched under 2.96, and O1 folds the per-block A+D bases that retail keeps. O1 only
looks closer because it does not schedule. ee-gcc 2.96 with scheduling off comes closest (register-blind 42) but
is not an approved profile and does not match. Marathon 58 lows on 003B8530 and 003E8790 reorder VU0 instructions
or stores.

D554 (work/r649/type-audit2.tsv): a prototype and type audit of the 28 other residual clean texts against matched
sources and include/ headers found two unfaithful declarations. 00336068 declared func_00578560 as long; it now
uses include/ee_time.h (u64) and casts the elapsed time to long, as retail's signed slti needs. 004A0F68 now uses
the shared dma_channel.h table. Scores are unchanged. Every argument-count conflict (0010D080 func_004F8770 and
func_0044CB10, 001CB3A0 func_005543A0) is confirmed by the retail call sites; the matched definitions just ignore
or lack the parameter.

D555 (work/r650/marathon60.tsv): marathon 60 found nothing adoptable on 8 rows. The lows (004AB930 15, 00579F38
31/47, 004A30B0 85, 003E8790 10) repeat the known rejected classes: moved MMIO, packet or VU0 stores, the src++
early read, constant temps, or return-type changes.

D556 (work/r651/stacking-sweeps7.tsv): stacking sweeps pass 7 gave 0 improving candidates on 00336068, 004A0F68,
004A6788 (extra sweeps only) and 004A5418. 004A6AF8, 004DEDC8, 0045DBB8 and 004A30B0 were skipped as byte-identical
to texts swept in D541/D550.

D557 (work/r652/scratch-rewrites15.tsv): fresh rewrites round 15 on the eight lowest rows gained nothing.
005B94A0 stays an allocation-only 8 (cursor, scoped entry and handler-local forms 8-18). Up-front register pointers
make 0049FF38 20. Inverting 00336068's count test breaks the block layout (55). Reading 003E8790's flags at its use
gives 15.

D558 (work/r653/marathon61.tsv): marathon 60/61 lows are not adoptable. 0045DBB8 116 adds the old d to pos before
recomputing it; retail stores m * d and reloads it. Its legitimate pieces (tail store order, a multi-use pr[1]
local) give 138-139. 004A30B0 86-94 and 004AB930 15 change the return type and move stores.

D559 (work/r654/permuter-pass4.tsv): permuter pass 4 found nothing adoptable. 00336068 reaches 1/98 only by
comparing count against an uninitialised variable (UB). That confirms retail compares against a register the
compiler cannot prove is 1. 0049FF38 8 reuses status for the constant 4. 00216988 cannot be fed to the permuter
(class constructor).

D560 (work/r655/marathon62.tsv): marathon 62 repeated the known rejected classes. 001024A8 19 needs a single-use alias
that reorders the case-1 stores. 0045DBB8 118, 004A30B0 87 and 004AB930 15 change the return type and move stores.

D561 (work/r656/oracle-aim6.tsv): oracle-aim round 6 found no gain on the eight recently changed texts. The only
improving variant (004A30B0 93) declares the void function int without a return. Hand rewrites at the named sites
gave equal or worse scores. These were 004A0F68's unlink branch order and loop form, and 004A6AF8's coordinate placement.

D562 (work/r657/twin-scan3.tsv): donor scan round 3 on the 26 "other" rows found three new same-unit donors.
These are 004A5688, 004A6290 and 004A7FA8, all macro donors. Their idioms gave equal or worse scores: 004A6788's
header order 109, 004A5418's Unaligned32 mask push 155, and 004A8CB8's SET32 registers (extra stores) or for loop 169.

D563 (work/r658/context-sweep.tsv): compile context does not move these rows. throw() on callee declarations changes
nothing, because none of the eight has EH cleanups. 00216988 already declares throw() exactly as its sibling 00216748.
Project-header forms (types.h, dma_channel.h) score equal. 004A5418 as C++ is 151.

D564 (work/r659/scratch-rewrites16.tsv): fresh rewrites round 16 gained nothing. 004AAAF0's appendFree branch sense
is retail's if (last >= 0) blocks[last].next = k; else freeHead = k. That form scores 28 against 13 because retail
also has an unexplained nop after that store. 0045D0E0's original reloads vel.x/vel.y after storing them; no tested
form reproduces that.

D565 (work/r660/marathon63.tsv): marathon 63 lows were all rejected. 00579F38 31 loops on dst != dst + n, which never
ends. 0058B8E8 90 makes i++ unreachable. 004A6AF8 55 changes return types. 003B8530 128 adds memory ops.
004DEDC8 needs more than the 200 s per-row budget to compile once.

D566 (work/r661/marathon64.tsv): marathon 64 lows were all rejected (added memory ops, changed call arguments,
constant temps, return types). With a 400 s budget, 004DEDC8 climbs but never steps below 96.

D567 (work/r662/sharedlocal-sweep.tsv): the 0036E4B8 shared-local pattern applies to only three rows, and no
shared form helps. 001024A8's q scores 20/25, 0045D0E0's nrm 33 or worse, and 00336068's lim 8/26 (gcse still
folds the constant).

D568 (work/r663/marathon65.tsv): deep marathon 65 (16/60/6/6, 400 s per arm) on the eight lowest rows found two
lows, both wrong. 003E8790 8 moves VU_MADDAZ after the result read, and 0049FF38 9 reads VU0 status after
writing it. Their memory order matches, but the computation changes. The other six rows did not improve.

D569 (work/r664/scratch-rewrites17.tsv): object/method rewrites (member functions, small classes, inline helpers in
each unit's style) score equal when they fully inline (00216988 12, 003E8790 11, 004AB9C0 15) and worse otherwise.
004AAD78, a matched sibling of 004AAAF0, uses the if (old >= 0) append form.

D570 (work/r665/oracle-aim7.tsv): oracle-aim round 7 wrote 399 variants for eight rows; every low breaks a rule. In
0049FF38 the 12s reorder statements that the oracle certifies as already in retail order, and in 00579F38 the lows
read the wrong byte or move a table load across the byte store. 00216988's order notes are all in the prologue.

D571 (work/r666/0057de48-draft5.tsv): 0057DE48's safe partial (work/r666/clean_0057DE48_partial.cpp) improves from
163/62 to 156/55 aligned/register-blind (oracle aligned 135 -> 131). The int and short arms now load straight into
sval and mask it for val, as retail does, and l sets size = 2 before testing for ll. A match still needs the UB fmt[1]
pre-read (owner question). Also open: the base/sval and digits/q register order and the fixed-block movz.

D572 (work/r667/0057de48-draft6.tsv): no further gain on 0057DE48 (stays 156/55). In the prefix loop,
while (i++ < plen) gives retail's loop shape, but gcc still copies i before the call instead of after it. The other
blockers stay compiler-bound: the register order, the movz select and the %F constant shifts.

D573 (work/r668/marathon66.tsv): climb marathon 66 (3 seeds, 8 rows); every low breaks a rule. 004AB930 15 moves a
store across an MMIO store, 004A8CB8 143 reorders the DMA packets, 00579F38 31-48 reads the wrong byte, and 0058B8E8
90 changes a signature. 004A30B0 85 adds memory ops, and 004A6788 108 and 004A6AF8 55 move memory ops.

D574 (work/r669/scratch-rewrites18.tsv): retail-order-first rewrites scored equal or worse on seven rows. Reordering
004A6AF8's coordinates changes nothing (the scheduler decides). A sibling-style 004A5418 orders memory closer to
retail but runs longer. The retail 004A30B0 symbol ends before its final dirty store. 004DEDC8 was not re-run.

D575 (work/r670/marathon67.tsv): climb marathon 67 found nothing usable. 0045DBB8 116 matches retail's memory order
but changes the return type and swaps two stores, and the other lows repeat D573's rejected kinds. 004DEDC8's scored
search cannot finish its first evaluation within 400 s.

D576 (work/r671/scratch-rewrites19.tsv, marathon68.tsv): alternative representations of each low row's gap gave no
gain (register pointers or macros, loop and compare forms, member access). 003EC2B8 reaches 4 only under the
excluded nosched1 profile. Climb marathon 68's lows (0049FF38 9, 003E8790 9/10) change semantics.

D577 (work/r672/loopform-sweep.tsv): exact loop rewrites (for, while or do-while; != against <; countdowns) scored
equal or worse on every row. 003E8790's goto loops still beat for/while (54).

D578 (work/r673/langmode-sweep.tsv): full C/C++ conversions under every profile. 00216988, 004AB930, 004A6AF8
and 003B8530 score equal as C. 003E8790 (60), 0045D0E0 (281), 00579F38 (55) and 004A5418 as C++ (206) are worse.

D579 (work/r674/marathon69.tsv): climb marathon 69 adopted nothing. Every low (003E8790 8, 004A6AF8 55, 0058B8E8 89,
004A6788 101, 0045DBB8 119, 004A8CB8 143) changes a signature, reorders stores or VU ops, or changes semantics.

D580 (work/r675/slots-sweep.tsv): oracle slots finds no source-level branch form behind the remaining gaps, and the
exact branch rewrites score equal or worse. In 004A5418, PUSH(u32, p, &mask) as the final copy brings memory order
closer but scores 82.

D581 (work/r676/marathon70.tsv): climb marathon 70's lows change semantics. 00579F38 31 never leaves its loop, 00579F38
47 reads src after the increment, and 0049FF38 9 reads the status before it is written. The other rows do not move.

D582 (work/r677/boundary-audit.tsv, marathon71.tsv): the boundary audit of all 146 residuals finds no wrong symbol
size or split. Its only anomaly is 00100000, the known crt0 nop fragment. Gaps between symbols are listed assembly
functions or alignment padding, and the .word lines are cvt.w.s. Climb marathon 71's lows are rejected.

D583 (work/r678/marathon72.tsv): climb marathon 72 adopted nothing. 001024A8 reaches 19 only through single-use
aliases. Without aliases, writing its case-1 stores in retail's order scores 20 and index order scores 45.

D584 (work/r679/marathon73.tsv): climb marathon 73 adopted nothing. Its lows on 0049FF38, 004A6AF8, 00579F38 and
004A6788 reorder stores or calls, change signatures, add aliases or change semantics.

D585 (work/r680/const-sweep.tsv): const qualifiers on read-only pointers, backed by matched prototypes, score
exactly equal on all 8 rows. Pointer const does not change code generation here.

D586 (work/r681/marathon74.tsv): climb marathon 74 adopted nothing. 004A6AF8 55 moves a store, 0058B8E8 89-98 drops a
memory op or breaks the semantics, and 004A8CB8 143/144 moves a store or changes a signature.

D587 (work/r682/marathon75.tsv): climb marathon 75 adopted nothing. 004AB930 drops to 15 only by moving the tag loads
past the self->tag store, against retail's order. The draft already has retail's memory order, so its remaining 29 are
register allocation.

D588 (work/r683/marathon76.tsv): climb marathon 76 adopted nothing. 00579E00 reaches 26 only with a loop that never
ends, as 00579F38 did. 004DEDC8 run alone at 450 s per arm finds no step.

D589 (work/r684/cleanroom-rewrites.tsv): from-scratch rewrites of seven drafts all scored worse than the current
texts: 004A30B0 95, 0058B8E8 116, 0045DBB8 235, 00579F38 65, 004A6788 206, 004A5418 154 and 003B8530 179. 0045D0E0
(10 of 283) was analysed but not redrafted.

D590 (work/r685/marathon77.tsv): climb marathon 77 adopted nothing. 0058B8E8 reaches 91 only by splitting the record
skip, with i++ before the do-while and rel++ after it. Both symmetric placements score 113-115. The other lows reorder
stores, change signatures, add memory ops or change the semantics.

D591 (work/r686/marathon78.tsv): climb marathon 78 adopted nothing. 0049FF38 reaches 9 only by reading $vi28 after the
ctc2, as before. 003E8790 reaches 10 only by moving VU_MADDAZ after VU_MADDW, which changes the result.

D592 (work/r687/45d0e0-cleanroom.tsv, 004a30b0-facts.tsv, marathon79.tsv): a from-scratch 0045D0E0 reaches 256 of 283.
It ends up with the current draft's structure (V2 operators, a dir reference, the same frame and induction registers).
The current draft's 10 come from two places. In 8 of them retail reloads vel.x and vel.y through &vel after the vel.y
store, where the draft reuses the register. The other 2 are the -2 mask and the obj+8 base swapping $s3 and $s4. None of
the natural respellings tried (set(), a vel reference, direct fields, a constructor) fixes either. Each one disturbs
register allocation (57-271); an if/else form scores the same 10. 004A30B0's symbol is 384 bytes, 96 instructions, and
ends with the dirty store in the jr delay slot. D574's boundary note was wrong: the draft is 93 instructions long.
Climb marathon 79 adopted nothing.

D593 (work/r688/order-search.tsv): an exhaustive declaration-placement and pure-statement order search found nothing
below base on 0010D080, 00336068, 003EC2B8, 0049FF38, 004AAAF0, 005B94A0, 004A5418 or 004A6788. It tried every
dependency-respecting order of each straight-line run with memory order held fixed, every legal declaration slot,
declaration/initializer splits and their combination, about 11,000 variants in all. These rows' gaps are not ordering.

D594 (work/r689/expr-search.tsv): an equivalent-expression search found nothing below base on the same eight rows. It
tried commutative swaps, bitwise regroups, comparison flips, zero-test forms and compound-assignment forms, as single
sites and within- and cross-line combinations, about 4,800 variants in all. 003EC2B8 has no operator to rewrite.

D595 (work/r690/marathon80.tsv): climb marathon 80 adopted nothing. 0049FF38 reaches 9 only with status read
uninitialized. 004A6788 reaches 101 only by reordering the vertex stores and reusing iu0 as the running u, which
changes the interpolation.

D596 (work/r691/lastmile.tsv, marathon81.tsv): the last-mile work changed neither row. 003EC2B8 stays 7: no natural
form gives ret a fourth reference or lengthens value's live range, so value (2 refs, live 13) is still allocated
before ret (3 refs, live 22). 0010D080 stays 2: every coherent pointer or reference form stores part[0].a through the
copy base $a2. Climb marathon 81 found only the known rejected 0049FF38 9.

D597 (work/r692/addrsweep2.tsv): a second address/field spelling sweep found nothing below base. It tried typed
field versus offset cast, index versus pointer arithmetic, struct pointer versus register macros or a reference, and
packet-base indexing: 20 variants on 7 rows, all equal or worse. 004A5418 has no site to respell.

D598 (work/r693/marathon82.tsv): climb marathon 82 adopted nothing. 0049FF38 9 is the known uninitialized read.
004A6788 103 needs a single-use alias and a loop update of iu0 that changes the interpolation; its clean parts alone
stay at 109.

D599 (work/r694/marathon83.tsv): climb marathon 83 adopted nothing. Every low came from store or VU reorders,
aliases, signature changes, added loads, a non-terminating loop or changed semantics: 003B8530 130, 0045DBB8 116,
004A30B0 85, 00579F38 31/47, 0058B8E8 90, 003E8790 9. The clean part of the 003E8790 low stays at 11.

D600 (work/r695/): consistency checkpoint and residual audit. The build report, progress measures, README line, tests
(157 OK) and source inventory agree with the canonical hashes, so no rebuild was needed. The audit refreshes all 146
residuals in blocked-audit.tsv, fixing 29 stale fields. Blocker classes (blocker-summary.tsv): hand-written 55,
vector-mmi 43, other 27, fpu-acc 7, volatile-shared 5, packet-macro 3, fragment 2, non-C 2, gp-sdk 2. Climb marathon
84 adopted nothing: 004A0F68 49 comes only from a *(&...) steering spelling, and 004A8CB8 132 calls func_004A8BB0
out of retail's order.

D601 (work/r696/marathon85.tsv): climb marathon 85 adopted nothing. 003E8790 reaches 8 only by moving VU_MADDAZ
after VU_MADDW, which changes the accumulator result; its clean parts alone stay at 11. 0049FF38 9 is the known
uninitialized read.

D602 (work/r697/marathon86.tsv): climb marathon 86 adopted nothing. 0058B8E8 98 splits the rel++/i++ skip pair
(rejected class; the symmetric form scores 113), and 0058B8E8 90 places i++ after break. The 004A6AF8, 004A8CB8 and
004A6788 lows change signatures, store order, the loop-invariant division or the interpolation.

D603 (work/r698/marathon87.tsv): climb marathon 87 adopted nothing. The lows repeat rejected classes: the 004A0F68
*(&...) spelling, store reorders, signature changes, constant temps and the 004A8CB8 loop-invariant move. All six
orders of 004A8CB8's three reciprocals score 153.

D604 (work/r699/marathon88.tsv): climb marathon 88 adopted nothing. 004AB930 reaches 17 by swapping the VIF1_STAT and
GS_BUSDIR stores, and 15 by moving self->tag above the tag loads. Both are against retail memory order. The other lows
repeat rejected classes.

D605 (work/r700/marathon89.tsv): climb marathon 89 adopted nothing. The only lows were 0049FF38 9 (uninitialized
read) and 003E8790 10 (the VU_MADDAZ accumulator reorder).

D606 (work/r701/cf-search2.tsv): the control-flow form search MATCHED 0045D0E0, now in src. Its loop ended in
`if (a) { if (b) { ...; continue; } } p->maskFlags(i, ~1);`. Writing the release call in the else arm of both ifs
instead of skipping it with continue gives retail's code; the semantics are the same because the call was the last
statement of the loop body. The other seven rows have nothing below base.

D607 (work/r702/cf-search3.tsv): the control-flow search on 14 more drafts found nothing below base (215 variants).
cf2.py now has a general cont_else kind, which reproduces the 0045D0E0 match automatically but has no site in these
drafts. Hand-written switch, guard and ternary forms tie or are worse.

D608 (work/r703/combined-search.tsv): combining the control-flow, expression, declaration and statement-order
families scored 7,288 pairs and triples on eight rows. Nothing went below base; the families do not compound.

D609 (work/r704/combined-search2.tsv): a second combined search scored 13,018 combinations on eight more rows and
adopted two exact forms. 00579F38 goes from 53 to 50: src++ now follows the dst store, and the divisor is computed
before m. Those are independent loads that retail interleaves, and the dst store still issues first. Draft 0045DBB8 goes
from 138 to 134 by commuting both l2 sums to uy * uy + ux * ux. All lows for 004AB930 (they swap volatile loads or move
the VIF1_STAT store) and 004A8CB8 (they hoist the per-pass colour reset, reset out inside the loop, or move the scale
division into the loop) were rejected.

D610 (work/r705/combined-search3.tsv): the third combined search scored 7,312 combinations on eight rows. The 004A30B0
work draft goes from 95 to 94 by declaring u32 *dma = (u32 *)c->cur before if (qwc). Retail loads 0x1F8 in the delay
slot of the non-likely beqz, so the load runs on both paths, and the single-load form from D446 is kept. The six aligned-diff
lows on 0057DE48 all hoist int digit = 0 out of the digit loop and were rejected. 004DEDC8 has no compilable context site.

D611 (work/r706/helper-combined.tsv): the helper families (repeated-run helpers at every occurrence, small helpers
inlined back at every use) were combined with the four generator families, 10,099 candidates on six rows. Nothing was
adopted. On 00579E00, writing bits()/real() as union locals scores 43, but ours stores the divisor to the stack and
reloads it, where retail uses mtc1. Every 0045DBB8 low needs the ruled-out D61 placement. The D610 004A30B0 94 form was
accepted.

D612 (work/r707/bcgen.tsv): a sweep of exact break/continue/loop forms on seven rows found nothing below base. Rewriting
003E8790's goto loops as while/for scores 54-244, and 0058B8E8's goto loop as do/for/while(1) scores 112-120. Retail's
goto block layout is needed there.

D613 (work/r708/marathon90.tsv): climb marathon 90 adopted nothing. 0049FF38 reached 9 by reading the cfc2 status after
the ctc2. 003E8790 reached 9 by moving VU_MADDW after VU_QMFC2 and retyping color. Both are rejected classes.

D614 (work/r709/taildup-sweep.tsv): a second shared-tail pass (duplicating or factoring common tails and returns) found
nothing below base. 003E8790 with the fallback duplicated scores 22; 0045DBB8 with tails factored scores 183-194;
0058B8E8 with the increments in every case scores 118.

D615 (work/r710/cert-liveness2.tsv): oracle certificates and 26 natural drafts aimed at the certified allocation and
priority decisions found nothing below base. 003EC2B8 and 005B94A0 need a priority change that no natural form gives.
0049FF38's address pair, 004AA168's mask complement and 001024A8's word loads do not follow from any tried spelling.

D455 (blocked-residual audit, work/r550/blocked-audit.tsv): all 210 unmatched functions in progress/report.json
were re-checked against tools/asm_policy.py (MAX_ASM=2, config/asm_vu0.txt, owner ruling 1). Blockers: codegen
near miss with admissible clean C 69 (one of them, 0057DE48, needs more than two asm statements), hand-written
asm 58, VU0/COP2/MMI bodies needing 4 or more asm statements 49, do-while/SET packet macros 9, volatile
shared state or asm volatile 7, FPU accumulator ops 7, fragments 3, $gp SDK shims 3, non-C float-constant
group 2, syscall stub tables 2, not code 1 (00616F24, a data table). No row became newly admissible.

D456 (climb marathon 21, work/r551/marathon21.tsv): 3 seeded climbs over 8 clean texts, every candidate filtered
by memory-op order against retail. Adopted: 00516B40 236 -> 235 (rec address computed after the mgr == 0 check;
memory order unchanged). Held for a ruling: 004A6290 99/130 at retail length with only b split as
u32 b = (y + h) << 16; b |= lx; (the consistent a/b split gives 106). All other candidates were rejected
(signature changes, store/call reorders, loads across stores, constant temps, wrong values).
D238 (correction): the D237 blind 20 for 004AA168 moved alpha = color & 0xFF000000 after the
spr->scaled store that reads alpha (a read of an uninitialised variable, UB), not just after the ppacb.
It is not valid (work/r334/REJECTED_UB_004AA168_20.c). With the mask computed after the ppacb and before
its use the count is 28 again (work/r334/cand_004AA168_28_alpha_after_ppacb.c). Clean best stays 28 of 27.

D241 (ruling): 00423DD8 is 9 of 34 with out[1] = in[1] * r.c + r.s * in[0] (commutative operand
order of the float multiply/add, accepted as natural source; was 10). 2 register-only differences
remain after forcing.
D252: 003EC2B8 (7 of 29) is certified at distance 1 on a global-allocation priority tie: value
(2 refs over 13 insns) is allocated before ret (3 refs over 22); retail allocates ret first. Callee
types, throw(), a by-value Str return and if/else shapes leave it at 7. The permuter matches it only
with a contrived `if (ret || value)` whose identical branches add dead refs (rejected).
D222: 00611CF0's clean form (no reused local) is 46 of 164 under the default profile (strict aliasing),
against 47 under ee-gcc2.96-no-strict-aliasing (work/r318/best_00611CF0_46.cpp); this file keeps the
as-written form. A profile sweep of every file here found no other profile gain.

D223: 00611CF0 clean 46 -> 39 (work/r319/best_00611CF0_39.cpp): the x/y and b7 copies as inline setters
with int parameters, setpos(voice, t->x, t->y) and finish(voice, t->b7) storing 0x20 then 0x88 in the
same order. Retail loads x/y with lw (the int fields, truncated by sh), not lhu, and loads b7 before
the 0x20 byte store. Left: t->b2 read before the 0x1f byte store, and the constant 1 in $s3 (ours $s7)
rotating $s3-$s7.

| Function | Differing | Instructions | Compiler profile |
|---|---:|---:|---|
| [00579F38](func_00579F38.cpp) | 50 (draft 1 short) | 72 | ee-gcc2.96-no-strict-aliasing |
| [004522D8](func_004522D8.cpp) | 16 (D508: upstream text with static inline helpers; 13 with do-while macros, rejected) | 54 | ee-gcc2.96-nsa-as2004 |
| [001024A8](func_001024A8.cpp) | 20 (fork strict, D268: work/r364/cand_001024A8_20.cpp; this upstream text is 14) | 80 | ee-gcc2.96-no-strict-aliasing |

| [003EC2B8](func_003EC2B8.cpp) | 7 | 29 | default |
| [00580CD8](func_00580CD8.c) | 156 (4 as written) | 186 | ee-gcc2.9-991111 |
| [00216988](func_00216988.cpp) | 12 | 303 | ee-gcc2.96-no-strict-aliasing |
| [004AB9C0](func_004AB9C0.c) | 15 | 35 | ee-gcc2.96-no-strict-aliasing |
| [004AB6D8](func_004AB6D8.cpp) | 114 (6 as written; upstream's newer draft [func_004AB6D8.c](func_004AB6D8.c), 6 as written, kept beside it) | 150 | ee-gcc2.96-no-strict-aliasing |
| [005786F0](func_005786F0.cpp) | 6 | 43 | default |
| [004A0F68](func_004A0F68.cpp) | 50 | 117 | ee-gcc2.96-nogcse |
| [003B8EA0](func_003B8EA0.cpp) | 166 clean (work/r628/t/003B8EA0.cpp; this upstream text is 0 with an unsupported `volatile`) | 218 | ee-gcc2.96-nsa-nosib-as2004 |
| [0011A2D8](func_0011A2D8.cpp) | 89 (8 with do-while) | 122 | ee-gcc2.96-no-strict-aliasing |
| [005B94A0](func_005B94A0.c) | 8 | 42 | ee-gcc2.9-991111 |
| [00578598](func_00578598.cpp) | 10 (asm-only, out of scope) | 22 | ee-gcc2.9-991111 |
| [003B8530](func_003B8530.cpp) | 140 clean (work/r415/clean_003B8530_140.cpp; this upstream text is 0 with an unsupported `volatile`, 119 without) | 198 | ee-gcc2.96-nsa-nosib-as2004 |
| [0049FF38](func_0049FF38.cpp) | 13 | 25 | default |
| [0010D080](func_0010D080.cpp) | 2 | 152 | ee-gcc2.96-no-strict-aliasing |
| [00336068](func_00336068.cpp) | 8 (2 contrived compare as written) | 98 | ee-gcc2.96-no-strict-aliasing |
| [003E8790](func_003E8790.cpp) | 11 (5 with the reused kind) | 262 | ee-gcc2.96-nsa-nosib-as2004 |

| [001CB3A0](func_001CB3A0.cpp) | 139 (fork strict, D389; this upstream text is 177-identical with two never-read strings, not accepted, D448 owner question) | 177 | ee-gcc2.96-no-strict-aliasing |
| [004AAAF0](func_004AAAF0.cpp) | 13 (fork strict, static inline helpers: work/r607/clean_004AAAF0_13.cpp; this text is 8 with a do-while LIST_REMOVE macro, rejected) | 161 | ee-gcc2.96-no-strict-aliasing |
| [004AB9C0](func_004AB9C0.c) | 15 | 35 | ee-gcc2.96-no-strict-aliasing |
| [005803E0](func_005803E0.c) | 2 | 21 | ee-gcc2.9-991111 |


## Archived research (not a C/C++ target)

- [004AC400](func_004AC400.cpp): historical three-instruction-off VU0 random-float draft.
  The original routine is classified as handwritten assembly in
  [config/asm_functions.txt](../config/asm_functions.txt) after extensive compiler trials.
  The draft is retained for reference; it is not an open C/C++ matching task or progress credit.

