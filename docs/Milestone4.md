# Milestone 4

## Overview

The primary focus of Milestone 4 was completing the remaining
functionalities of Verity, implementing data persistence,
addressing critical bugs, and improving the overall console
experience.

This milestone brought together the different modules developed
throughout the month, with particular emphasis on application
reliability, data integrity, maintainability, and usability.

---

## 1. Final Features Added

### Binary File I/O and Data Persistence

Implemented binary file I/O to address the limitation of storing
application data exclusively in memory.

The persistence implementation allows application data to be
saved and restored between sessions, eliminating the need to
recreate records every time the application is launched.

The implementation includes:

- Serialization and deserialization of application data.
- Reconstruction of domain objects from stored data.
- Preservation of unique identifiers, relationships, and timestamps.
- Restoration of previously registered users and financial records.
- Preservation of group memberships and pending invitations.

I introduced additional constructors  in domain classes to
support the reconstruction of existing objects without generating
new identifiers or overwriting their original timestamps.

### Collaborative Financial Management

Expanded the group management module to support:

- Creating financial groups.
- Viewing groups and their respective members.
- Inviting individuals through their email addresses.
- Viewing and accepting pending group invitations.
- Recording shared group expenses.
- Associating individual financial records with group transactions.

Group membership is maintained through unique user identifiers,
while pending invitations are associated with email addresses.

---

## 2. Refactoring Improvements

### Centralized Application Data

Combined application data into a dedicated data structure,
reducing the responsibility of the main `App` class and simplifying
the implementation of data persistence.

This provides a more organized approach to managing shared
application data and its lifecycle.

### Separation of Responsibilities

Continued separating application responsibilities into dedicated
domain classes, controllers, and reusable utility functions.

The resulting structure separates:

- Domain models and their associated data.
- Authentication and user management.
- Financial transaction management.
- Budget management and validation.
- Group management.
- Console presentation and input handling.
- Data persistence.

This reduced unnecessary coupling and improves the readability
and maintainability of the codebase.

### Group Selection

I Refined the group selection functionality to ensure that group
selection and retrieval operate on the same collection.

Introduced a clearer distinction between selecting from the
active user's groups and selecting from an explicitly supplied
collection of groups using an overloaded method.

---

## 3. Bug Fixes

### Incorrect Group Selection

Fixed an inconsistency in `GroupController::SelectedGroup()`
where the selected index could be obtained from one collection
but used to retrieve a group from another collection.

The selection and retrieval processes now operate on the same
collection, preventing incorrect group selection and potential
out-of-bounds access.

### Invalid Vector Indexing

Added validation for group selection results before accessing
elements within a vector.

This prevents invalid memory access when:

- No groups are available.
- No valid selection is made.
- A selection result is outside the expected range.

### Null Pointer Dereferencing

Introduced additional null pointer checks in group-related
operations.

These checks prevent operations from accessing an unavailable
active user or dereferencing an unresolved user reference
when displaying group members.

### Duplicate Group Memberships and Invitations

Improved group membership and invitation validation to prevent:

- Duplicate pending invitations.
- Duplicate group memberships.
- Users inviting themselves.
- Users joining groups without a valid invitation.
- Duplicate groups appearing in a user's group collection.

Particular attention was given to menu selections, numeric
values, required text fields, and confirmation prompts.

---

## ✨ 4. Usability Updates

### Console Display Management

Improved the organization of console output by introducing
a screen-based approach to console presentation.

The objective was to reduce unnecessary output accumulation
while preserving relevant information during user interactions.

### About Verity Screen

Expanded the About Verity screen to communicate the application's
purpose, core features, philosophy, and technical information.

The screen also provides a dynamic count of registered users.

### Operation Feedback

Improved confirmation and feedback messages for operations
such as:

- User authentication.
- Transaction creation and modification.
- Group creation.
- Group invitations and membership registration.
- Operation cancellation.
- User logout.

These improvements help users understand the outcome of their
actions and navigate the application with greater confidence.

---