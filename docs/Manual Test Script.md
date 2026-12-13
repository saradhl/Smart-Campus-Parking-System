# Manual Test Script (Phase 3)

This script tests every feature through the screens, the way a real user would, and covers every acceptance test (AT) in Section 10.
Type exactly what the **Type** column shows. Press Enter after each value. "Enter" alone means press Enter without typing anything.

**Before you start**
1. Close the program. Delete the `data` folder in the project folder, so the test starts from the sample data.
2. In Code::Blocks choose the **App** target and press **F9**.

Menu numbers used in this script:
- Start screen: `1` Sign in, `2` Test external systems, `0` Exit
- Test external systems: `1` sensor update, `2` heartbeat, `3` gate, `4` identity system on/off, `5` clock + minutes, `6` clock + days, `7` real clock, `0` back
- Student, Faculty and Staff: `1` Register vehicle, `2` My vehicles, `3` Apply for permit, `4` My permits, `5` Availability, `6` Join waiting list, `7` My waiting list, `8` My violations, `9` Appeal, `10` My appeals, `11` Notifications
- Parking Administrator: `1` Review applications, `2` Visitor permit, `3` Availability, `4` Add violation type, `5` Change fine, `6` Reports
- Security Officer: `1` Check permit status, `2` Record violation
- Appeals Officer: `1` Review appeals, `2` Notifications

## A. Sign-in and external systems

| # | Type | Expected result | AT |
|---|---|---|---|
| A1 | `1`, `1001`, `9999` | `Invalid university ID or password.` | AT-01B |
| A2 | `2`, `3`, `NOPE-1` | `DENY - gate stays closed` (unknown plate) | AT-06B |
| A3 | `3`, `NTR-321` | `DENY` (permit is Pending) | AT-06B |
| A4 | `3`, `MNA-456` | `DENY` (permit expired) | AT-06B |
| A5 | `3`, `ABC-123` | `ALLOW - gate opens` | AT-06A |
| A6 | `4` (identity system off), `3`, `ABC-123` | `ALLOW` (the gate uses the stored permit) | AT-06C |
| A7 | `0`, `1` | `Sign-in is temporarily unavailable. Please try again later.` | NFR-AVL-01 |
| A8 | `2`, `4` (identity system on), `0` | back to the start screen | |

## B. Student (Ahmed)

| # | Type | Expected result | AT |
|---|---|---|---|
| B0 | `1`, `1001`, `1234` | `Welcome, Ahmed Hassan (Student).` 11 options, with no "Review permit applications" and no "View reports" | AT-01A, AT-16A |
| B1 | `1`, `DEF-555`, `Kia`, `Picanto`, `Blue` | `[OK] Vehicle DEF-555 registered.` | AT-02A |
| B2 | `2`, `2`, `Kia`, `Picanto`, `Green` | `[OK] Vehicle DEF-555 updated.` | AT-02A |
| B3 | `1`, `GHI-777`, `Fiat`, `Tipo`, `Red` | `[!] You already have 2 vehicles registered.` | AT-02B |
| B4 | `3`, `2`, `2` (Spring 2027), `y`, Enter | `[!] A disability-priority application needs supporting proof...` | AT-03A |
| B5 | `3`, `2`, `2`, `n` | `[OK] Application #5 submitted for Spring 2027. Status: Pending.` | AT-03A |
| B6 | `5`, `1` (Lot A), `y` | Lot A is Full. `[OK] You joined the waiting list ... Your place: 2.` | AT-12A |
| B7 | `6`, `2` (Lot B) | `[!] Lot B - Engineering has 12 free space(s), so you do not need to join...` | AT-12A |
| B8 | `9`, `2`, `photo.jpg` | `[!] The appeal window is closed (... within 7 calendar days).` | AT-10B |
| B9 | `9`, `1`, `receipt.pdf` | `[OK] Appeal #1 submitted. Status: Pending.` | AT-10A |
| B10 | `10` | `Appeal #1 ... Pending (under review)` | AT-10A |
| B11 | `0` | `Signed out.` | |

## C. Staff (Mona)

| # | Type | Expected result | AT |
|---|---|---|---|
| C1 | `1`, `1003`, `1234`, `4`, `1`, `2` | Permit #3 shows `Expired`, then `[OK] Permit #3 renewed for Spring 2027. Status: Pending` | AT-03A |
| C2 | `8` | `You have no violations.` (she cannot see Ahmed's violations) | AT-10B |
| C3 | `0` | `Signed out.` | |

## D. Parking Administrator (Hana)

| # | Type | Expected result | AT |
|---|---|---|---|
| D0 | `1`, `2001`, `1234` | Administrator menu with 6 options | |
| D1 | `1`, `2` (Nour's application), `y`, `2`, Enter | Shows `nour_medical_report.pdf`, then `[OK] Proof accepted`, then `[!] A rejection reason is required.` | AT-04A, AT-04B |
| D2 | `1`, `2`, `1` | `[OK] Application #4 approved.` | AT-04A |
| D3 | `1`, `1` (Mona), `2`, `Old vehicle documents` | `[OK] Application #3 rejected.` | AT-04B |
| D4 | `1`, `1` (Ahmed), `1` | `[OK] Application #5 approved.` | |
| D5 | `2`, `VIS-100`, `Honda`, `Civic`, `Gray`, *today's date* | `[OK] Visitor permit #6 issued for VIS-100, valid on <today> only.` | AT-03B |
| D6 | `4`, `Double parking`, `Uses two spaces`, `200` | `[OK] Violation type "Double parking" created with a fine of 200.00 EGP.` | AT-09A |
| D7 | `0` | `Signed out.` | |

## E. Gate after the decisions

| # | Type | Expected result | AT |
|---|---|---|---|
| E1 | `2`, `3`, `VIS-100` | `ALLOW` (visitor permit for today) | AT-03B, AT-06A |
| E2 | `3`, `DEF-555` | `DENY` (approved, but Spring 2027 has not started) | AT-06B |
| E3 | `3`, `MNA-456`, `0` | `DENY` (rejected) | AT-06B |

## F. Security Officer (Youssef)

| # | Type | Expected result | AT |
|---|---|---|---|
| F1 | `1`, `3001`, `1234`, `1`, `ABC-123` | `VALID - Semester permit #1, Approved, 2026-09-01 to 2027-01-31` | AT-06A |
| F2 | `1`, `VIS-100` | `VALID - Visitor permit #6 ...` | AT-06A |
| F3 | `2`, `ABC-123`, `4`, Enter | `[OK] Violation #4 recorded and linked to the owner. Fine: 200.00 EGP.` | AT-07A, AT-08A |
| F4 | `2`, `ZZZ-000`, `4`, Enter | `[OK] Violation #5 recorded as Unregistered Vehicle (no linked account). Fine: 200.00 EGP.` | AT-07B, AT-08A |
| F5 | `0` | `Signed out.` | |

## G. Change the fine, then record again

| # | Type | Expected result | AT |
|---|---|---|---|
| G1 | `1`, `2001`, `1234`, `5`, `4`, `250`, `0` | `[OK] "Double parking" now has a fine of 250.00 EGP for violations recorded from now on.` | AT-09A |
| G2 | `1`, `3001`, `1234`, `2`, `XYZ-789`, `4`, Enter, `0` | `[OK] Violation #6 recorded and linked to the owner. Fine: 250.00 EGP.` (violation #4 keeps 200) | AT-09A |

## H. Appeals

| # | Type | Expected result | AT |
|---|---|---|---|
| H1 | `1`, `1001`, `1234`, `9`, `3`, `dashcam.mp4`, `0` | `[OK] Appeal #2 submitted. Status: Pending.` | AT-10A |
| H2 | `1`, `4001`, `1234`, `2` | Notifications: two new appeals waiting for review | AT-15A |
| H3 | `1`, `1`, `1`, Enter | `[!] A decision reason is required.` | AT-11A |
| H4 | `1`, `1`, `1`, `Permit was valid` | `[OK] Appeal #1 Accepted. The fine was cancelled.` | AT-11A |
| H5 | `1`, `1`, `2`, `Car blocked two spaces`, `0` | `[OK] Appeal #2 Rejected. The fine stays active.` | AT-11B |
| H6 | `1`, `1001`, `1234`, `11` | Notifications: both appeal decisions, the violation for ABC-123, and the approval of permit #5 | AT-15A |
| H7 | `8`, `0` | Violation #1: `Fine: 200.00 EGP (cancelled) - Appeal accepted`. Violation #4: `Appeal rejected`, fine active | AT-11A, AT-11B |

## I. Waiting list

The Lot A queue now holds Mona (Staff) and Ahmed (Student). Nour's disability priority was approved in D1.

| # | Type | Expected result | AT |
|---|---|---|---|
| I1 | `1`, `1004`, `1234`, `6`, `1`, `0` | `[OK] You joined ... Your place: 1.` (approved disability ranks first) | AT-13A |
| I2 | `2`, `1`, `1`, `29`, `0` | `[OK] Lot A - Main Gate now shows 1 of 30 free.` (Nour gets the offer) | AT-05A, AT-14A |
| I3 | `1`, `1004`, `1234`, `7`, `1`, `0` | Shows `OFFER: accept before ...`, then `[OK] Confirmed: a space is free in Lot A` | AT-14A |
| I4 | `2`, `1`, `1`, `29`, `1`, `1`, `30`, `0` | Mona gets an offer, then the lot is `Full (0 of 30 free)` again | |
| I5 | `1`, `1003`, `1234`, `7`, `1`, `0` | `[!] No space is free ... You keep your place (1) in the waiting list.` | AT-14B |
| I6 | `2`, `1`, `1`, `29`, `5`, `16`, `0` | Mona gets a new offer, then the clock moves 16 minutes | AT-14C |
| I7 | `1`, `1001`, `1234`, `5`, `0`, `0` | All three lots show `Data unavailable` (no heartbeat for more than 10 minutes) | NFR-AVL-02 |
| I8 | `2`, `1`, `1`, `29`, `0` | `now shows 1 of 30 free` (the sensors work again; Ahmed, who is next, gets the offer) | AT-14C |
| I9 | `1`, `1003`, `1234`, `11` | `Your offer for Lot A - Main Gate expired, so you were removed ... You can join again as a new request.` | AT-14C |
| I10 | `7`, `0` | `You are not on any waiting list.` | AT-14C |
| I11 | `2`, `1`, `1`, `30`, `0`, then `1`, `1003`, `1234`, `6`, `1`, `0` | `[OK] You joined ... at <new time>` (she rejoins as a new request) | AT-14C |

## J. Reports

| # | Type | Expected result | AT |
|---|---|---|---|
| J1 | `1`, `2001`, `1234`, `6`, `4`, `2026-12-01`, `2026-12-31`, `0` | Report with three parts: Permits, Parking occupancy, Recorded violations | AT-16A |
| J2 | `1`, `6001`, `1234`, `1`, `4`, `2026-12-01`, `2026-12-31`, `0` | The same report for University Management | AT-16A |

## K. Appeal reminder and roles

| # | Type | Expected result | AT |
|---|---|---|---|
| K1 | `1`, `1002`, `1234`, `9`, `1`, `photo.jpg`, `0` | `[OK] Appeal #3 submitted. Status: Pending.` | AT-10A |
| K2 | `2`, `6`, `7`, `0` | The clock moves 7 days (5 working days) | |
| K3 | `1`, `4001`, `1234`, `2`, `0` | `Reminder: appeal #3 ... has not been decided within 5 working days.` | AT-15B |
| K4 | `1`, `5001`, `1234`, `1`, `1001`, `2`, `0` | `[OK] Role updated to Faculty.` | FR-01 |
| K5 | `2`, `7`, `0`, `0` | Back to the real clock, then `Goodbye.` | |

**After the test:** delete the `data` folder again to go back to the sample data.
