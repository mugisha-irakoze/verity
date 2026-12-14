# Verity – Development Documentation

## Features Added

On top of the existing features (Authentication, Expense and Income management and Budget creation and validation against Expenses) I added:

- Group management with support for group creation, membership, invitations, and shared expenses.
- Individual contribution tracking through the GroupTransaction class and automatic record of an expense transaction record upon creation of a group transaction.

## Updates to System Design

- Transitioned from a centralized App class to a Model-View-Controller (MVC) architecture.
- Introduced dedicated controllers to coordinate application operations.
- Introduced views to handle console input and data presentation.
- Implemented TransactionController as a parent class for IncomeController and ExpenseController.
- Renamed the original BudgetController namespace to BudgetRules to better reflect its responsibilities.
- Introduced Group and GroupTransaction classes to model collaborative financial management.
- Maintained centralized application state within App, with controllers accessing it through references.

## Refactoring Improvements

- Decomposed the original App class, which contained over 1,400 lines of code.
- Reduced method complexity by separating responsibilities into smaller, reusable methods.
- Made use of inheritance to eliminate duplicated transaction operations.
- Centralized category and status definitions within the Labels namespace.
- Extracted financial aggregation and presentation logic into appropriate components.
- Reduced unnecessary variable definitions and repetitive implementations.
- Simplified menu action delegation within the App class.

## Input Validation Improvements

- Centralized input validation through reusable Console methods.
- Introduced confirmation prompts before sensitive operations.
- Implemented budget overlap validation to prevent conflicting budgets.

## What Changed and Why

| Change                             | Reason                                                                        |
| ---------------------------------- | ----------------------------------------------------------------------------- |
| MVC architecture                   | Improve separation of concerns, readability, and maintainability.             |
| Dedicated controllers              | Distribute application responsibilities across specialized modules.           |
| Dedicated views                    | Separate console interaction from application logic where necessary.          |
| TransactionController inheritance  | Eliminate duplicated functionality between income and expense controllers.    |
| Labels namespace                   | Avoid repeated category and status definitions.                               |
| BudgetRules namespace              | Separate financial calculations and validation from application coordination. |
| Group and GroupTransaction classes | Support collaborative financial management and individual contributions.      |
| Shared state through references    | Avoid unnecessary data duplication across controllers.                        |
| Reusable validation methods        | Improve consistency, reliability, and data integrity.                         |
