# Ragel Native JSON Benchmark harness

This focused harness uses the Native JSON Benchmark's `data/jsonchecker` suite and its three performance input files. Run it from this directory with:

```sh
make clean && make test
```

The CSV output has `suite,case,expected,actual,elapsed_us` columns. `conformance` runs both Ragel lexical validation and the C recursive parser. `lexical` measures only Ragel lexical validation.

The full Native JSON performance suite is not yet a valid comparison for this parser: the local implementation has an 8192-byte input limit and its `Context` API does not produce a DOM for statistics or stringification. The harness therefore does not claim full-parser performance results for `canada.json`, `citm_catalog.json`, or `twitter.json`.

The published `results.csv` contains 34/34 matching JSON-checker cases (3 valid and 31 invalid) and valid lexical validation on all three performance inputs. Timings are from the local run, not a full-parser benchmark.
