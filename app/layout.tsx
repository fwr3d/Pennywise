import type { Metadata } from "next";
import "./globals.css";

export const metadata: Metadata = {
  title: "Penny-Wise",
  description: "Track transactions, budgets, and monthly spending reports.",
};

export default function RootLayout({
  children,
}: Readonly<{
  children: React.ReactNode;
}>) {
  return (
    <html lang="en">
      <body>{children}</body>
    </html>
  );
}
