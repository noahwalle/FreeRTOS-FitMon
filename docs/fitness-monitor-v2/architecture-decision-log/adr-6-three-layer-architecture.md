# ADR-6: Adopt 3-Layer Architecture (Logic, Device, Hardware)

**Status**: Accepted

## Context
We need a scalable and maintainable architecture that separates concerns between business logic, device communication, and hardware integration.

## Decision
Adopt a 3-layer architecture:
- Logic Layer: Business rules, data processing, UI coordination
- Device Layer: Abstracts device-specific APIs
- Hardware Layer: Direct communication with physical devices

## Consequences
- Clear separation of concerns
- Easier testing and mocking
- Facilitates future hardware changes
 
