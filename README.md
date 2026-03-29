# Penny-Wise

Penny-Wise is now a TypeScript web app built with Next.js for easy deployment on Vercel.

It keeps the core ideas from the original C++ project:
- Add income and expense transactions
- Create category budgets with weekly, monthly, or yearly periods
- View totals for income, expenses, and net income
- Search and filter transactions
- Generate a current-month spending report
- Track budget usage and warnings

## Tech Stack

- Next.js
- TypeScript
- React
- Browser `localStorage` for persistence

## Why `localStorage` Instead Of Text Files

The original C++ version saved data to local text files. That pattern does not work well on Vercel because deployed server instances do not provide durable local file storage.

This web version stores transactions and budgets in the browser using `localStorage`, which means:
- It works on Vercel without a backend
- Each browser keeps its own saved data
- Clearing browser storage will remove the saved data

## Run Locally

```bash
npm install
npm run dev
```

Then open [http://localhost:3000](http://localhost:3000).

## Production Build

```bash
npm run build
npm run start
```

## Deploy To Vercel

1. Push this folder to GitHub.
2. Import the repository into Vercel.
3. Keep the default framework detection for Next.js.
4. Deploy.

No extra environment variables are required for the current version.

## Project Structure

```text
app/
  globals.css      Global styling
  layout.tsx       App layout and metadata
  page.tsx         Main dashboard UI
lib/
  pennywise.ts     Typed finance models and calculations
```

## Notes

- The legacy C++ source files are still in the repo for reference.
- This version is frontend-only. If you want shared accounts or cloud sync later, the next step would be adding a database and API routes.
