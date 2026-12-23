#include "money_account.hh"

template <typename T>
inline T LimitedAmount(T available, T amount)
{
    return amount < available ? amount : available;
}

MoneyAccount * InitializeMoneyAccount(MoneyAccount * account)
{
    account->balance = 500;
    account->daily_total_exceeded_five_digits = 0;
    account->balance_exceeded_eight_digits = 0;
    account->balance_reached_one_billion_g = 0;
    account->daily_history.count = 0;
    account->seasonal_history.count = 0;
    account->daily_maximum.income = 0;
    account->daily_maximum.expense = 0;
    account->seasonal_maximum.income = 0;
    account->seasonal_maximum.expense = 0;
    StartMoneyAccountSeason(account);
    return account;
}

void AddMoneyToAccount(MoneyAccount * account, u32 amount)
{
    if (account->seasonal_history.Empty()) {
        MoneyAccountRecord record;
        record.Clear();
        account->seasonal_history.Append(record);
    }
    if (account->daily_history.Empty()) {
        MoneyAccountRecord record;
        record.Clear();
        account->daily_history.Append(record);
    }

    u32 old_balance = account->GetBalance();
    account->balance = old_balance + LimitedAmount(1000000000u - old_balance, amount);
    if (account->balance > 99999999)
        account->balance_exceeded_eight_digits = 1;

    MoneyAccountRecord & daily_record = account->daily_history.Last();
    MoneyAccountRecord & seasonal_record = account->seasonal_history.Last();
    daily_record.income += LimitedAmount(1000000000u - daily_record.income, amount);
    seasonal_record.income += LimitedAmount(1000000000u - seasonal_record.income, amount);
    if (daily_record.income > 99999)
        account->daily_total_exceeded_five_digits = 1;
    if (account->balance == 1000000000u)
        account->balance_reached_one_billion_g = 1;
}

bool SubtractMoneyFromAccount(MoneyAccount * account, u32 amount)
{
    // Native callers also get an empty record when a purchase is rejected.
    if (account->seasonal_history.Empty()) {
        MoneyAccountRecord record;
        record.Clear();
        account->seasonal_history.Append(record);
    }
    if (account->daily_history.Empty()) {
        MoneyAccountRecord record;
        record.Clear();
        account->daily_history.Append(record);
    }

    if (amount > account->balance)
        return false;
    account->balance -= LimitedAmount(account->balance, amount);

    MoneyAccountRecord & daily_record = account->daily_history.Last();
    MoneyAccountRecord & seasonal_record = account->seasonal_history.Last();
    daily_record.expense += LimitedAmount(1000000000u - daily_record.expense, amount);
    seasonal_record.expense += LimitedAmount(1000000000u - seasonal_record.expense, amount);
    if (daily_record.expense > 99999)
        account->daily_total_exceeded_five_digits = 1;
    return true;
}

void StartMoneyAccountDay(MoneyAccount * account)
{
    if (!account->daily_history.Empty()) {
        u32 maximum = account->daily_maximum.income;
        u32 current = account->daily_history.Last().income;
        if (maximum < current)
            account->daily_maximum.income = current;
        maximum = account->daily_maximum.expense;
        current = account->daily_history.Last().expense;
        if (maximum < current)
            account->daily_maximum.expense = current;
    }
    while (account->daily_history.Size() >= 30)
        account->daily_history.Erase(account->daily_history.Begin());
    MoneyAccountRecord record;
    record.Clear();
    account->daily_history.Append(record);
}

void StartMoneyAccountSeason(MoneyAccount * account)
{
    if (!account->daily_history.Empty()) {
        u32 maximum = account->daily_maximum.income;
        u32 current = account->daily_history.Last().income;
        if (maximum < current)
            account->daily_maximum.income = current;
        maximum = account->daily_maximum.expense;
        current = account->daily_history.Last().expense;
        if (maximum < current)
            account->daily_maximum.expense = current;
    }
    if (!account->seasonal_history.Empty()) {
        u32 maximum = account->seasonal_maximum.income;
        u32 current = account->seasonal_history.Last().income;
        if (maximum < current)
            account->seasonal_maximum.income = current;
        maximum = account->seasonal_maximum.expense;
        current = account->seasonal_history.Last().expense;
        if (maximum < current)
            account->seasonal_maximum.expense = current;
    }
    while (account->seasonal_history.Size() >= 4)
        account->seasonal_history.Erase(account->seasonal_history.Begin());
    MoneyAccountRecord seasonal_record;
    seasonal_record.Clear();
    account->seasonal_history.Append(seasonal_record);
    MoneyAccountRecord daily_record;
    daily_record.Clear();
    account->daily_history.Assign(1, daily_record);
}

MoneyAccountRecord const * GetMoneyAccountDailyRecord(MoneyAccount const * account, u32 index)
{
    return account->daily_history.GetRecord(index);
}

MoneyAccountRecord const * GetMoneyAccountSeasonalRecord(MoneyAccount const * account, u32 index)
{
    return account->seasonal_history.GetRecord(index);
}

u32 GetMoneyAccountMaximumDailyIncome(MoneyAccount const * account)
{
    u32 const & current = account->daily_history.Last().income;
    u32 const & maximum = account->daily_maximum.income;
    u32 const & result = maximum < current ? current : maximum;
    return result;
}

u32 GetMoneyAccountMaximumDailyExpense(MoneyAccount const * account)
{
    u32 const & current = account->daily_history.Last().expense;
    u32 const & maximum = account->daily_maximum.expense;
    u32 const & result = maximum < current ? current : maximum;
    return result;
}

u32 GetMoneyAccountMaximumSeasonalIncome(MoneyAccount const * account)
{
    u32 const & current = account->seasonal_history.Last().income;
    u32 const & maximum = account->seasonal_maximum.income;
    u32 const & result = maximum < current ? current : maximum;
    return result;
}

u32 GetMoneyAccountMaximumSeasonalExpense(MoneyAccount const * account)
{
    u32 const & current = account->seasonal_history.Last().expense;
    u32 const & maximum = account->seasonal_maximum.expense;
    u32 const & result = maximum < current ? current : maximum;
    return result;
}
