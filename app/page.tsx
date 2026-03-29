"use client";

import { useEffect, useMemo, useState } from "react";
import {
  calculateBudgetSnapshots,
  calculateDashboardSummary,
  calculateMonthlyReport,
  createBudget,
  createTransaction,
  deleteTransactionById,
  filterTransactionsByCategory,
  searchTransactions,
  sortTransactionsNewestFirst,
  type Budget,
  type BudgetPeriod,
  type DashboardSummary,
  type MonthlyReport,
  type Transaction,
  type TransactionType,
} from "@/lib/pennywise";

type TransactionForm = {
  description: string;
  amount: string;
  category: string;
  type: TransactionType;
  notes: string;
};

type BudgetForm = {
  category: string;
  limit: string;
  period: BudgetPeriod;
  notes: string;
};

const TRANSACTIONS_KEY = "penny-wise-transactions";
const BUDGETS_KEY = "penny-wise-budgets";

const transactionDefaults: TransactionForm = {
  description: "",
  amount: "",
  category: "",
  type: "expense",
  notes: "",
};

const budgetDefaults: BudgetForm = {
  category: "",
  limit: "",
  period: "monthly",
  notes: "",
};

export default function HomePage() {
  const [transactions, setTransactions] = useState<Transaction[]>([]);
  const [budgets, setBudgets] = useState<Budget[]>([]);
  const [transactionForm, setTransactionForm] =
    useState<TransactionForm>(transactionDefaults);
  const [budgetForm, setBudgetForm] = useState<BudgetForm>(budgetDefaults);
  const [searchTerm, setSearchTerm] = useState("");
  const [categoryFilter, setCategoryFilter] = useState("all");
  const [mounted, setMounted] = useState(false);

  useEffect(() => {
    try {
      const savedTransactions = window.localStorage.getItem(TRANSACTIONS_KEY);
      const savedBudgets = window.localStorage.getItem(BUDGETS_KEY);

      if (savedTransactions) {
        setTransactions(sortTransactionsNewestFirst(JSON.parse(savedTransactions)));
      }

      if (savedBudgets) {
        setBudgets(JSON.parse(savedBudgets));
      }
    } catch {
      setTransactions([]);
      setBudgets([]);
    } finally {
      setMounted(true);
    }
  }, []);

  useEffect(() => {
    if (mounted) {
      window.localStorage.setItem(TRANSACTIONS_KEY, JSON.stringify(transactions));
    }
  }, [mounted, transactions]);

  useEffect(() => {
    if (mounted) {
      window.localStorage.setItem(BUDGETS_KEY, JSON.stringify(budgets));
    }
  }, [mounted, budgets]);

  const categories = useMemo(() => {
    return Array.from(
      new Set([
        ...transactions.map((transaction) => transaction.category),
        ...budgets.map((budget) => budget.category),
      ]),
    )
      .filter(Boolean)
      .sort((left, right) => left.localeCompare(right));
  }, [budgets, transactions]);

  const visibleTransactions = useMemo(() => {
    const byCategory =
      categoryFilter === "all"
        ? transactions
        : filterTransactionsByCategory(transactions, categoryFilter);

    return searchTerm.trim()
      ? searchTransactions(byCategory, searchTerm)
      : byCategory;
  }, [categoryFilter, searchTerm, transactions]);

  const budgetSnapshots = useMemo(
    () => calculateBudgetSnapshots(budgets, transactions),
    [budgets, transactions],
  );

  const dashboardSummary: DashboardSummary = useMemo(
    () => calculateDashboardSummary(transactions),
    [transactions],
  );

  const monthlyReport: MonthlyReport = useMemo(() => {
    if (!mounted) {
      return {
        label: "Current month",
        income: 0,
        expenses: 0,
        net: 0,
        topExpenseCategories: [],
      };
    }

    return calculateMonthlyReport(transactions, new Date());
  }, [mounted, transactions]);

  function handleTransactionSubmit(event: React.FormEvent<HTMLFormElement>) {
    event.preventDefault();

    const amount = Number(transactionForm.amount);
    if (!transactionForm.description.trim() || !transactionForm.category.trim()) {
      return;
    }

    if (!Number.isFinite(amount) || amount <= 0) {
      return;
    }

    const nextTransaction = createTransaction({
      description: transactionForm.description.trim(),
      amount,
      category: transactionForm.category.trim(),
      type: transactionForm.type,
      notes: transactionForm.notes.trim(),
    });

    setTransactions((current) =>
      sortTransactionsNewestFirst([nextTransaction, ...current]),
    );
    setTransactionForm(transactionDefaults);
  }

  function handleBudgetSubmit(event: React.FormEvent<HTMLFormElement>) {
    event.preventDefault();

    const limit = Number(budgetForm.limit);
    if (!budgetForm.category.trim() || !Number.isFinite(limit) || limit <= 0) {
      return;
    }

    const nextBudget = createBudget({
      category: budgetForm.category.trim(),
      limit,
      period: budgetForm.period,
      notes: budgetForm.notes.trim(),
    });

    setBudgets((current) => [nextBudget, ...current]);
    setBudgetForm(budgetDefaults);
  }

  function handleDeleteTransaction(id: string) {
    setTransactions((current) => deleteTransactionById(current, id));
  }

  return (
    <main className="page-shell">
      <section className="hero">
        <div>
          <p className="eyebrow">Vercel-ready personal finance dashboard</p>
          <h1>Penny-Wise</h1>
          <p className="hero-copy">
            A TypeScript version of your C++ money manager with transactions,
            budgets, summaries, search, and monthly reporting.
          </p>
        </div>
        <div className="hero-card">
          <span>Storage</span>
          <strong>Browser local storage</strong>
          <p>
            Your data stays in the browser, which works reliably on Vercel where
            server files are not persistent.
          </p>
        </div>
      </section>

      <section className="stats-grid">
        <StatCard label="Total Income" value={formatCurrency(dashboardSummary.totalIncome)} />
        <StatCard
          label="Total Expenses"
          value={formatCurrency(dashboardSummary.totalExpenses)}
        />
        <StatCard label="Net Income" value={formatCurrency(dashboardSummary.netIncome)} />
        <StatCard
          label="Tracked Transactions"
          value={String(dashboardSummary.transactionCount)}
        />
      </section>

      <section className="content-grid">
        <div className="stack">
          <Panel
            title="Add Transaction"
            description="Record income or expenses with notes and categories."
          >
            <form className="form-grid" onSubmit={handleTransactionSubmit}>
              <label>
                Description
                <input
                  value={transactionForm.description}
                  onChange={(event) =>
                    setTransactionForm((current) => ({
                      ...current,
                      description: event.target.value,
                    }))
                  }
                  placeholder="Paycheck, groceries, gas..."
                  required
                />
              </label>
              <label>
                Amount
                <input
                  value={transactionForm.amount}
                  onChange={(event) =>
                    setTransactionForm((current) => ({
                      ...current,
                      amount: event.target.value,
                    }))
                  }
                  inputMode="decimal"
                  min="0.01"
                  placeholder="0.00"
                  required
                />
              </label>
              <label>
                Category
                <input
                  value={transactionForm.category}
                  onChange={(event) =>
                    setTransactionForm((current) => ({
                      ...current,
                      category: event.target.value,
                    }))
                  }
                  placeholder="Food, Salary, Travel..."
                  required
                />
              </label>
              <label>
                Type
                <select
                  value={transactionForm.type}
                  onChange={(event) =>
                    setTransactionForm((current) => ({
                      ...current,
                      type: event.target.value as TransactionType,
                    }))
                  }
                >
                  <option value="expense">Expense</option>
                  <option value="income">Income</option>
                </select>
              </label>
              <label className="full-width">
                Notes
                <textarea
                  value={transactionForm.notes}
                  onChange={(event) =>
                    setTransactionForm((current) => ({
                      ...current,
                      notes: event.target.value,
                    }))
                  }
                  placeholder="Optional context for this transaction"
                  rows={3}
                />
              </label>
              <button className="primary-button" type="submit">
                Save transaction
              </button>
            </form>
          </Panel>

          <Panel
            title="Transactions"
            description="Search, filter by category, and delete entries."
          >
            <div className="toolbar">
              <input
                value={searchTerm}
                onChange={(event) => setSearchTerm(event.target.value)}
                placeholder="Search description, category, or notes"
              />
              <select
                value={categoryFilter}
                onChange={(event) => setCategoryFilter(event.target.value)}
              >
                <option value="all">All categories</option>
                {categories.map((category) => (
                  <option key={category} value={category}>
                    {category}
                  </option>
                ))}
              </select>
            </div>

            <div className="table-shell">
              <table>
                <thead>
                  <tr>
                    <th>Description</th>
                    <th>Amount</th>
                    <th>Category</th>
                    <th>Type</th>
                    <th>Date</th>
                    <th />
                  </tr>
                </thead>
                <tbody>
                  {visibleTransactions.length === 0 ? (
                    <tr>
                      <td colSpan={6} className="empty-state">
                        No transactions match the current filters.
                      </td>
                    </tr>
                  ) : (
                    visibleTransactions.map((transaction) => (
                      <tr key={transaction.id}>
                        <td>
                          <strong>{transaction.description}</strong>
                          {transaction.notes ? <span>{transaction.notes}</span> : null}
                        </td>
                        <td>{formatCurrency(transaction.amount)}</td>
                        <td>{transaction.category}</td>
                        <td>
                          <span
                            className={
                              transaction.type === "income"
                                ? "type-pill income"
                                : "type-pill expense"
                            }
                          >
                            {transaction.type}
                          </span>
                        </td>
                        <td>{formatDate(transaction.date)}</td>
                        <td>
                          <button
                            className="ghost-button"
                            type="button"
                            onClick={() => handleDeleteTransaction(transaction.id)}
                          >
                            Delete
                          </button>
                        </td>
                      </tr>
                    ))
                  )}
                </tbody>
              </table>
            </div>
          </Panel>
        </div>

        <div className="stack">
          <Panel
            title="Add Budget"
            description="Set a weekly, monthly, or yearly cap for a category."
          >
            <form className="form-grid" onSubmit={handleBudgetSubmit}>
              <label>
                Category
                <input
                  value={budgetForm.category}
                  onChange={(event) =>
                    setBudgetForm((current) => ({
                      ...current,
                      category: event.target.value,
                    }))
                  }
                  placeholder="Food, Entertainment, Utilities..."
                  required
                />
              </label>
              <label>
                Limit
                <input
                  value={budgetForm.limit}
                  onChange={(event) =>
                    setBudgetForm((current) => ({
                      ...current,
                      limit: event.target.value,
                    }))
                  }
                  inputMode="decimal"
                  min="0.01"
                  placeholder="0.00"
                  required
                />
              </label>
              <label>
                Period
                <select
                  value={budgetForm.period}
                  onChange={(event) =>
                    setBudgetForm((current) => ({
                      ...current,
                      period: event.target.value as BudgetPeriod,
                    }))
                  }
                >
                  <option value="monthly">Monthly</option>
                  <option value="weekly">Weekly</option>
                  <option value="yearly">Yearly</option>
                </select>
              </label>
              <label className="full-width">
                Notes
                <textarea
                  value={budgetForm.notes}
                  onChange={(event) =>
                    setBudgetForm((current) => ({
                      ...current,
                      notes: event.target.value,
                    }))
                  }
                  placeholder="Optional reminder or budget context"
                  rows={3}
                />
              </label>
              <button className="primary-button" type="submit">
                Save budget
              </button>
            </form>
          </Panel>

          <Panel
            title="Budget Status"
            description="Spending progress updates based on matching expense transactions."
          >
            <div className="budget-list">
              {budgetSnapshots.length === 0 ? (
                <p className="empty-copy">No budgets saved yet.</p>
              ) : (
                budgetSnapshots.map((budget) => (
                  <article className="budget-card" key={budget.id}>
                    <div className="budget-head">
                      <div>
                        <h3>{budget.category}</h3>
                        <p>
                          {budget.period} budget • {formatDate(budget.startDate)} to{" "}
                          {formatDate(budget.endDate)}
                        </p>
                      </div>
                      <span className={`status-pill ${budget.status.toLowerCase()}`}>
                        {budget.status}
                      </span>
                    </div>
                    <div className="budget-metrics">
                      <strong>{formatCurrency(budget.spent)}</strong>
                      <span>spent of {formatCurrency(budget.limit)}</span>
                    </div>
                    <div className="progress-track" aria-hidden="true">
                      <div
                        className="progress-fill"
                        style={{ width: `${Math.min(budget.percentageUsed, 100)}%` }}
                      />
                    </div>
                    <div className="budget-foot">
                      <span>{budget.percentageUsed.toFixed(1)}% used</span>
                      <span>{formatCurrency(budget.remaining)} left</span>
                    </div>
                    {budget.notes ? <p className="budget-note">{budget.notes}</p> : null}
                  </article>
                ))
              )}
            </div>
          </Panel>

          <Panel
            title="Monthly Report"
            description="Break down the current month by income, expenses, and top categories."
          >
            <div className="report-summary">
              <div>
                <span>Month</span>
                <strong>{monthlyReport.label}</strong>
              </div>
              <div>
                <span>Income</span>
                <strong>{formatCurrency(monthlyReport.income)}</strong>
              </div>
              <div>
                <span>Expenses</span>
                <strong>{formatCurrency(monthlyReport.expenses)}</strong>
              </div>
              <div>
                <span>Net</span>
                <strong>{formatCurrency(monthlyReport.net)}</strong>
              </div>
            </div>

            <div className="category-breakdown">
              {monthlyReport.topExpenseCategories.length === 0 ? (
                <p className="empty-copy">No expense activity recorded for this month.</p>
              ) : (
                monthlyReport.topExpenseCategories.map((entry) => (
                  <div className="category-row" key={entry.category}>
                    <span>{entry.category}</span>
                    <strong>{formatCurrency(entry.total)}</strong>
                  </div>
                ))
              )}
            </div>
          </Panel>
        </div>
      </section>
    </main>
  );
}

function Panel({
  title,
  description,
  children,
}: Readonly<{
  title: string;
  description: string;
  children: React.ReactNode;
}>) {
  return (
    <section className="panel">
      <div className="panel-heading">
        <h2>{title}</h2>
        <p>{description}</p>
      </div>
      {children}
    </section>
  );
}

function StatCard({
  label,
  value,
}: Readonly<{
  label: string;
  value: string;
}>) {
  return (
    <article className="stat-card">
      <span>{label}</span>
      <strong>{value}</strong>
    </article>
  );
}

function formatCurrency(value: number) {
  return new Intl.NumberFormat("en-US", {
    style: "currency",
    currency: "USD",
    maximumFractionDigits: 2,
  }).format(value);
}

function formatDate(value: string) {
  return new Intl.DateTimeFormat("en-US", {
    month: "short",
    day: "numeric",
    year: "numeric",
  }).format(new Date(`${value}T00:00:00`));
}
