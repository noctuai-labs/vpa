# NCT - Kafka library

Support for Apache Kafka connector.


## Tests

Integration tests (with real Kafka instance) are disabled by default.

In order to run them, you should set the CMake `INTEGRATION_TESTS_KAFKA` variable.

You can achieve this by running:

```bash
root@48961a2e902d:/workspace/sources/build# cmake .. -D INTEGRATION_TESTS_KAFKA=TRUE
root@48961a2e902d:/workspace/sources/build# ctest
```

## License

Project code is available under [AGPL-3.0-only](../../../LICENSE). A separate Enterprise license is available for proprietary use of our code.
