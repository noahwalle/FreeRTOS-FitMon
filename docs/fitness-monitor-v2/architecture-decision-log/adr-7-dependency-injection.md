# ADR-7: Use Dependency Injection for Device Layer Modules

**Status**: Accepted

## Context
We want to swap or mock device modules easily during testing or platform-specific builds.

## Decision
Use dependency injection to provide Device Layer modules to the Logic Layer.

## Consequences
- Improved testability
- More flexible architecture