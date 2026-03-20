# ASP-Based-Approach-for-Measuring-Inconsistency-in-STL

Build the project:
* ```mkdir build```
* ```cd build```
* ```cmake ..```
* ```make```

### Notes
* To generate a Makefile using cmake the packages bison and re2c need
to be installed, otherwise the clingo library cannot be compiled
* The directory ```benchmarks``` contains the benchmarks used in the experimental evaluation
* The generator (```stl_generator.py```) used for creating the benchmarks can also be found in the ```benchmarks``` directory 

### Usage
```./im_app <path_to_file> <im>```
* ```<path_to_file>```: path to knowledge base
* ```<im>```: inconsistency measure (```t``` or ```a```)

Example: ```./im_app ../benchmarks/NF1/nf1_m3_f10.txt t```
