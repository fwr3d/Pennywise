export type TransactionType = "income" | "expense";
export type BudgetPeriod = "monthly" | "weekly" | "yearly";
export type BudgetStatus = "GOOD" | "MODERATE" | "WARNING" | "OVER-BUDGET";

export type Transaction = {
  id: string;
  description: string;
  amount: number;
  category: string;
  type: TransactionType;
  date: string;
  notes: string;
};

export type Budget = {
  id: string;
  category: string;
  limit: number;
  period: BudgetPeriod;
  startDate: string;
  endDate: string;
  notes: string;
};

export type BudgetSnapshot = Budget & {
  spent: number;
  remaining: number;
  percentageUsed: number;
  status: BudgetStatus;
};

export type DashboardSummary = {
  totalIncome: number;
  totalExpenses: number;
  netIncome: number;
  transactionCount: number;
  expenseBreakdown: Array<{ category: string; total: number }>;
};

export type MonthlyReport = {
  label: string;
  income: number;
  expenses: number;
  net: number;
  topExpenseCategories: Array<{ category: string; total: number }>;
};

export function createTransaction(input: {
  description: string;
  amount: number;
  category: string;
  type: TransactionType;
  notes?: string;
}): Transaction {
  return {
    id: createId("TXN"),
    description: input.description,
    amount: roundMoney(input.amount),
    category: input.category,
    type: input.type,
    date: getTodayISO(),
    notes: input.notes ?? "",
  };
}

export function createBudget(input: {
  category: string;
  limit: number;
  period: BudgetPeriod;
  notes?: string;
}): Budget {
  const startDate = getTodayISO();

  return {
    id: createId("BUD"),
    category: input.category,
    limit: roundMoney(input.limit),
    period: input.period,
    startDate,
    endDate: addBudgetPeriod(startDate, input.period),
    notes: input.notes ?? "",
  };
}

export function addBudgetPeriod(startDate: string, period: BudgetPeriod) {
  const nextDate = new Date(`${startDate}T00:00:00`);

  if (period === "weekly") {
    nextDate.setDate(nextDate.getDate() + 7);
  } else if (period === "monthly") {
    nextDate.setDate(nextDate.getDate() + 30);
  } else {
    nextDate.setDate(nextDate.getDate() + 365);
  }

  return formatLocalISODate(nextDate);
}

export function filterTransactionsByCategory(
  transactions: Transaction[],
  category: string,
) {
  return transactions.filter((transaction) => transaction.category === category);
}

export function searchTransactions(
  transactions: Transaction[],
  searchTerm: string,
) {
  const normalized = searchTerm.trim().toLowerCase();

  return transactions.filter((transaction) =>
    [transaction.description, transaction.category, transaction.notes].some((value) =>
      value.toLowerCase().includes(normalized),
    ),
  );
}

export function deleteTransactionById(
  transactions: Transaction[],
  id: string,
) {
  return transactions.filter((transaction) => transaction.id !== id);
}

export function sortTransactionsNewestFirst(transactions: Transaction[]) {
  return [...transactions].sort((left, right) => {
    return right.date.localeCompare(left.date) || right.id.localeCompare(left.id);
  });
}

export function calculateDashboardSummary(
  transactions: Transaction[],
): DashboardSummary {
  const totalIncome = roundMoney(
    transactions
      .filter((transaction) => transaction.type === "income")
      .reduce((sum, transaction) => sum + transaction.amount, 0),
  );

  const totalExpenses = roundMoney(
    transactions
      .filter((transaction) => transaction.type === "expense")
      .reduce((sum, transaction) => sum + transaction.amount, 0),
  );

  const expenseMap = new Map<string, number>();

  for (const transaction of transactions) {
    if (transaction.type !== "expense") {
      continue;
    }

    expenseMap.set(
      transaction.category,
      roundMoney((expenseMap.get(transaction.category) ?? 0) + transaction.amount),
    );
  }

  const expenseBreakdown = [...expenseMap.entries()]
    .map(([category, total]) => ({ category, total }))
    .sort((left, right) => right.total - left.total);

  return {
    totalIncome,
    totalExpenses,
    netIncome: roundMoney(totalIncome - totalExpenses),
    transactionCount: transactions.length,
    expenseBreakdown,
  };
}

export function calculateBudgetSnapshots(
  budgets: Budget[],
  transactions: Transaction[],
): BudgetSnapshot[] {
  return budgets.map((budget) => {
    const spent = roundMoney(
      transactions
        .filter(
          (transaction) =>
            transaction.type === "expense" &&
            transaction.category === budget.category &&
            transaction.date >= budget.startDate &&
            transaction.date <= budget.endDate,
        )
        .reduce((sum, transaction) => sum + transaction.amount, 0),
    );

    const remaining = roundMoney(budget.limit - spent);
    const percentageUsed =
      budget.limit === 0 ? 0 : Number(((spent / budget.limit) * 100).toFixed(1));

    return {
      ...budget,
      spent,
      remaining,
      percentageUsed,
      status: getBudgetStatus(percentageUsed),
    };
  });
}

export function calculateMonthlyReport(
  transactions: Transaction[],
  today = new Date(),
): MonthlyReport {
  const label = new Intl.DateTimeFormat("en-US", {
    month: "long",
    year: "numeric",
  }).format(today);

  const monthKey = `${today.getFullYear()}-${String(today.getMonth() + 1).padStart(2, "0")}`;
  const currentMonthTransactions = transactions.filter((transaction) =>
    transaction.date.startsWith(monthKey),
  );

  const income = roundMoney(
    currentMonthTransactions
      .filter((transaction) => transaction.type === "income")
      .reduce((sum, transaction) => sum + transaction.amount, 0),
  );

  const expenses = roundMoney(
    currentMonthTransactions
      .filter((transaction) => transaction.type === "expense")
      .reduce((sum, transaction) => sum + transaction.amount, 0),
  );

  const categoryTotals = new Map<string, number>();

  for (const transaction of currentMonthTransactions) {
    if (transaction.type !== "expense") {
      continue;
    }

    categoryTotals.set(
      transaction.category,
      roundMoney((categoryTotals.get(transaction.category) ?? 0) + transaction.amount),
    );
  }

  const topExpenseCategories = [...categoryTotals.entries()]
    .map(([category, total]) => ({ category, total }))
    .sort((left, right) => right.total - left.total);

  return {
    label,
    income,
    expenses,
    net: roundMoney(income - expenses),
    topExpenseCategories,
  };
}

function getBudgetStatus(percentageUsed: number): BudgetStatus {
  if (percentageUsed >= 100) {
    return "OVER-BUDGET";
  }

  if (percentageUsed >= 80) {
    return "WARNING";
  }

  if (percentageUsed >= 50) {
    return "MODERATE";
  }

  return "GOOD";
}

function createId(prefix: "TXN" | "BUD") {
  return `${prefix}_${Date.now()}_${Math.floor(Math.random() * 1000)}`;
}

function getTodayISO() {
  return formatLocalISODate(new Date());
}

function roundMoney(value: number) {
  return Number(value.toFixed(2));
}

function formatLocalISODate(date: Date) {
  const year = date.getFullYear();
  const month = String(date.getMonth() + 1).padStart(2, "0");
  const day = String(date.getDate()).padStart(2, "0");
  return `${year}-${month}-${day}`;
}
