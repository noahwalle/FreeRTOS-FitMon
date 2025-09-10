# ADR-2: Naming Convention

**Status**: Accepted

## Context
Throughout each module, variable and function names are not consistent. This makes the code hard to read and hinders development. The naming convention must make the program easy to develop and read. Names must be short and convey meaning.
Options include snake case, camel case, title case, upper case and lower case. 

Function names should include the following information for readability:
- what module the function belongs to
- what the function does

## Decision
For the testing suite we have chosen snake case for function names as camel case becomes difficult to read for long names.

For production code we have chosen camel case for function names and lower snake case for variables. This has the dual advantage of being readable and allowing the reader to differentiate between a function and variable quickly.

For macros we have chosen upper snake case.

## Consequences
The only drawback is we had to go back and fix inconsistencies.

A helpful side effect of our naming is that VS Code autocomplete is much more helpful.