set [rw-d] UINTN Levenshtein ([r---] STRING A, [r---] STRING B) {
    set [rw-d] UINTN LenA = StringLength(A);
    set [rw-d] UINTN LenB = StringLength(B);
    set [rw-d] UINTN I = 0;

    while (I <= LenA) {
        set [rw-d] UINTN J = 0;

        while (J <= LenB) {
            MatrixSet(I, J, 0);
            J += 1;
        }

        I += 1;
    }

    I = 1;

    while (I <= LenA) {
        set [rw-d] UINTN J = 1;

        while (J <= LenB) {
            set [rw-d] UINTN Cost = 0;

            if (StringAt(A, I - 1) != StringAt(B, J - 1)) {
                Cost = 1;
            }

            set [rw-d] UINTN Del = MatrixGet(I - 1, J) + 1;
            set [rw-d] UINTN Ins = MatrixGet(I, J - 1) + 1;
            set [rw-d] UINTN Sub = MatrixGet(I - 1, J - 1) + Cost;
            set [rw-d] UINTN Best = Del;

            if (Ins < Best) {
                Best = Ins;
            }

            if (Sub < Best) {
                Best = Sub;
            }

            MatrixSet(I, J, Best);
            J += 1;
        }

        I += 1;
    }

    return MatrixGet(LenA, LenB);
}
