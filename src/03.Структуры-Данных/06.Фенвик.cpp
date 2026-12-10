struct fen{
    //реализация двумерного Д.Фенвика (подсчет суммы и изменение суммы на n-мерной матрице). Для n-мерного случая нужно просто n ифов
    //подсчет суммы
    int sum (int x, int y){
        int result = 0;
        for (int i = x; i >= 0; i = (i & (i+1)) - 1)
            for (int j = y; j >= 0; j = (j & (j+1)) - 1)
                result += t[i][j];
        return result;
    }
    //изменение
    void inc (int x, int y, int delta){
        for (int i = x; i < n; i = (i | (i+1)))
            for (int j = y; j < m; j = (j | (j+1)))
                t[i][j] += delta;
    }
};
