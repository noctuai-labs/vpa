run-clang-tidy-10 -export-fixes .clang-tidy-report -p /workspace/sources/build/
./scripts/check_clang_output.py .clang-tidy-report