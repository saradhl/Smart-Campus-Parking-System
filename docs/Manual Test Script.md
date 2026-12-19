# Manual Test Script (Phase 3)

Five acceptance tests from Section 10, run by hand in the program.

**Before you start:** delete the `data` folder, then run the **App** target in Code::Blocks (F9).
Type the values in the **Type** column in order and press Enter after each one. "Enter" means press Enter without typing.

| AT | Type | Expected result |
|---|---|---|
| **AT-01A** Sign in with an assigned role | `1`, `1001`, `1234` | `Welcome, Ahmed Hassan (Student).` The menu has no "Review permit applications". |
| | `0` | `Signed out.` |
| **AT-04B** Require a rejection reason | `1`, `2001`, `1234`, `1`, `1`, `y` | Nour's proof is shown, then `[OK] Proof accepted.` |
| | `2`, Enter | `[!] A rejection reason is required.` |
| | `1`, `1`, `2`, `Old vehicle documents` | `[OK] Application #4 rejected.` |
| | `0` | `Signed out.` |
| **AT-06A** Validate an approved permit | `2`, `3`, `ABC-123`, `0` | `ALLOW - gate opens` |
| | `1`, `3001`, `1234`, `1`, `ABC-123` | `VALID - Semester permit #1, Approved, ...` |
| **AT-07A** Record a violation | `2`, `ABC-123`, `1`, Enter | `[OK] Violation #4 recorded and linked to the owner. Fine: 200.00 EGP.` |
| | `0` | `Signed out.` |
| **AT-12A** Join the waiting list only for a full lot | `1`, `1001`, `1234`, `6`, `1` | `[OK] You joined the waiting list for Lot A - Main Gate ... Your place: 2.` |
| | `6`, `2` | `[!] Lot B - Engineering has 12 free space(s), so you do not need to join...` |
| | `0`, `0` | `Goodbye.` |
