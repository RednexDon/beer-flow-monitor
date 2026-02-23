# System Overview

## Primary Goals

1. Clean multiple beer lines efficiently
2. Daisy-chain keg couplers together for cleaning
3. Avoid expensive specialty cleaning adapters
4. Maintain leak-free, durable beer line connections
5. Optimize hardware using practical, serviceable solutions

## System Specs

| Parameter        | Value                    |
|------------------|--------------------------|
| Taps             | 6                        |
| Total beer line  | ~150 ft (estimated)      |
| Line topology    | Daisy-chained for cleaning |
| Cleaning method  | Recirculating pump       |
| Gas              | 70/30 beer gas           |
| Operating pressure | Up to ~35-40 PSI       |

## Architecture

```
[Kegs] -> [Sanke D Couplers] -> [1/4" EVA Barrier Line] -> [3/16" Restriction Line (~12ft)] -> [Taps]
                                                                                                  |
                                                                                           6 draft taps
```

During cleaning, couplers are removed from kegs and chained together
to form a recirculating loop through all lines.

## Design Philosophy

This is a small commercial-grade draft installation optimized for:

- Reliability
- Serviceability
- Low long-term maintenance
- Practical, cost-effective solutions available in Canada
