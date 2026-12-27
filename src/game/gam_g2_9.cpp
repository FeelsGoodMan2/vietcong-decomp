// Part A (large): editor undo recorder (0x1003ac70), empty on purpose (see proof in scratch/REPORT.md).

struct s_NOD;

struct s_ED_slot {
    void RecordUndo(int a, s_NOD *e, void *data);
};

// STUB: GAME 0x1003ac70 editor undo only, empty on purpose
void s_ED_slot::RecordUndo(int a, s_NOD *e, void *data)
{
}
