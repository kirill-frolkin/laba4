
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    int num_groups;
    cout << "Введите количество групп избирателей: ";
    cin >> num_groups;

    vector<string> candidates = {"A", "B", "C"};
    vector<int> counts(num_groups);
    vector<vector<int>> ballots(num_groups, vector<int>(3));

    for (int i = 0; i < num_groups; i++)
    {
        cout << "Группа " << i + 1 << ". Количество человек: ";
        cin >> counts[i];
        cout << "Введите приоритеты (0 для A, 1 для B, 2 для C) через пробел: ";
        for (int j = 0; j < 3; j++)
        {
            cin >> ballots[i][j];
        }
    }

    // Метод Борда
    vector<int> scores(3, 0);
    for (int i = 0; i < num_groups; i++)
    {
        for (int pos = 0; pos < 3; pos++)
        {
            scores[ballots[i][pos]] += counts[i] * (2 - pos);
        }
    }

    cout << "\n--- РЕЗУЛЬТАТЫ ---" << endl;
    cout << "Баллы Борда: A:" << scores[0] << " B:" << scores[1] << " C:" << scores[2] << endl;

    // Метод Кондорсе
    int total_voters = 0;
    for (int c : counts)
        total_voters += c;

    int winner_idx = -1;
    for (int i = 0; i < 3; i++)
    {
        bool is_condorcet = true;
        for (int j = 0; j < 3; j++)
        {
            if (i == j)
                continue;
            int wins = 0;
            for (int k = 0; k < num_groups; k++)
            {
                int posI, posJ;
                for (int p = 0; p < 3; p++)
                {
                    if (ballots[k][p] == i)
                        posI = p;
                    if (ballots[k][p] == j)
                        posJ = p;
                }
                if (posI < posJ)
                    wins += counts[k];
            }
            if (wins <= total_voters / 2)
                is_condorcet = false;
        }
        if (is_condorcet)
            winner_idx = i;
    }

    if (winner_idx != -1)
        cout << "Победитель Кондорсе: " << candidates[winner_idx] << endl;
    else
        cout << "Победитель Кондорсе: Нет (парадокс)" << endl;

    return 0;
}