# Project & Portfolio 1

### Mugisha Irakoze

Hello my name is Mugisha Irakoze. I am a student from Rwanda. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br>
🏆 Accomplishments - What is something I "leveled up" on this week
<br>
🔮 Next Steps - What I plan to prioritize and do next

<br>

### Week 1

### Overview
    
This past week, I completed the User, Transaction, App classes and also the Helper and Console namespaces Iimplemented user registration, sign-in, and separate menus for guest and authenticated sessions. I also implemented transaction recording, using an enum to distinguish between income and expenses, and a table to display transactions filtered by the active user.
    
### Challenges
    
The main challenge was determining how to organize my classes and their responsibilities while accounting for features I plan to implement later. I am addressing this by considering how my current implementation will accommodate future features without unnecessarily complicating the code.
    
### Accomplishments
    
I particularly enjoyed working on the console UI and finding ways to present data in a more organized and readable format. I have also become more comfortable with using GitHub Issues to manage my development process.
    
### Next Steps
    
I plan to prioritize the Group and GroupTransaction classes, allowing users to create groups, record shared expenses, and track individual contributions. I also want to start working on data persistence using File I/O.
### Week 2

#### Overview

This past week, I focused on implementing the core features of Verity while refactoring my previous implementation to accommodate the planned functionalities more effectively. I refactored the Transaction class into two specialized classes, Income and Expense, and implemented their core functionalities. I also completed the financial overview, transaction aggregation, and budget management features, including budget creation, viewing, updating, deletion, and expense validation against active budgets. I also redesigned the Menu for improved navigation experience . 
#### Challenges

One of the main challenges was coming up with an appropriate data structure to store and navigate a multi-level menu while associating each menu option with its corresponding action. Another challenge was implementing budget aggregation and ensuring that expenses are correctly associated with budgets based on their category, ownership, and active period. I addressed these challenges by separating responsibilities, introducing reusable utility methods, and implementing controllers to handle aggregation and validation independently of the application flow. 
### Accomplishments
This week, I improved my understanding of inheritance, polymorphism, pointers, and data aggregation in C++. I am also getting more comfortable with structuring a C++ application in a modular and maintainable manner. 
### Next Steps

My priority before Week 3 is to complete the collaborative finance functionalities. Although authenticated users can already create groups, I still need to implement adding and inviting members through their email addresses. I also plan to implement the GroupTransaction class, which will extend the Expense class with group-specific properties and functionalities to support shared expenses and bill splitting. Finally, I plan to complete the user account functionalities, including profile management, password changes, and preferences for console colors and sound settings.

### Week 3

1. ### Overview
    
    This past week, I focused on refactoring Verity into something close to MVC architecture (Model, view, Controller) and implementing the Group feature. My main goal was to improve code organization, readability, and maintainability.
    
    ### Improvements
    
    I broke down the App class, which had over 1,400 lines of code, into separate controllers and views while minimizing code duplication. I also introduced a TransactionController parent class to share common functionality between IncomeController and ExpenseController. For the Group feature, I introduced Group and GroupTransaction classes to manage group membership and shared expenses. For each class I have previously created they were more like Data models I introduced each one's respective Controller to handle the logics which were originally handled in App class, where necessary I introduced a separate view to handle direct interaction with the user.
    
    ### Challenges
    
    The main challenge was determining how to distribute responsibilities across controllers and views while maintaining existing functionality. I addressed this by identifying shared operations, taking advantage of inheritance, and centralizing reusable definitions.
    
    ### Feedback
    
    I received positive feedback on my refactoring approach, along with suggestions to test each module individually and document their responsibilities and interactions. I plan to use this feedback as I finalize the further refactor individual functions, introduce file persistence, and prepare the project for submission next week.

### Week 4

### Overview

This past week, my primary focus was completing the remaining features of Verity and ensuring that the different modules Integration between all modules and a lot of testing. I worked on data persistence using binary file I/O, finalized group financial management in version 1, and addressed issues identified during testing.

### Project Wrap-Up

Before submitting my final project, I focused on completing data persistence, improving input validation, fixing bugs, and polishing the console interface. I also reviewed the application's overall flow to ensure consistency across its different modules and updated the project documentation.

### Challenges

One of my biggest challenges was implementing data persistence for objects containing dynamically allocated data and interconnected relationships. I overcame this by serializing individual fields, saving some fields as string where possible and converting back on reading and reconstructing objects when loading data. Rather than introducing unnecessary abstractions, I prioritized a functional implementation that could be refactored later.

### Biggest Takeaway

Beyond becoming more comfortable with pointers, memory management, and object-oriented programming in C++, my biggest takeaway was the importance of doing development as a structured engineering process. Using GitHub Issues and Project boards helped me develop better planning habits, manage complexity, and become more intentional about my development decisions.

### Future Development

If I continued developing Verity, I would use modern C++ practices, particularly smart pointers and RAII, improve the persistence architecture, and introduce automated testing. Eventually, I would like to move Verity from the console by introducing a graphical interface, database-backed persistence, and networking capabilities that would allow users to collaborate on group finances across multiple devices in realtime.
