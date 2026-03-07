// Databricks notebook source
val a = sc.parallelize(List("A","B","C","D"))

// COMMAND ----------

val b = a.map(x=>(x,1))

// COMMAND ----------

b.collect

// COMMAND ----------

val b = a.map((_,1))

// COMMAND ----------

b.collect

// COMMAND ----------

val a = sc.parallelize(List("Apple","Banana","canberry","Orange"))

// COMMAND ----------

a.collect

// COMMAND ----------

val b = a.map(x=> (x,x.length))

// COMMAND ----------

b.collect

// COMMAND ----------

val a = sc.parallelize(List(1,2,3,4,5)).map(x=>List(x,x,x))

// COMMAND ----------

a.collect

// COMMAND ----------

val a = sc.parallelize(List(1,2,3,4,5)).flatMap(x=>List(x,x))

// COMMAND ----------

a.collect

// COMMAND ----------

val rdda = sc.parallelize(List("aaaa","bbbb","cccc"))

// COMMAND ----------

rdda.filter(_.equals("aaaa")).collect

// COMMAND ----------

rdda.filter(_.contains("a")).collect

// COMMAND ----------

val a= sc.parallelize(List(("Mumbai",4000),("Delhi",4000),("Chennai",1000),("Kolkata",7000)))

// COMMAND ----------

a.filter(_._2.equals(4000)).collect

// COMMAND ----------

a.filter(_._2 > 3000).collect

// COMMAND ----------

a.filter(_._2 > 3000).filter(_._2 <6000).collect

// COMMAND ----------

// sample (true/false ,fraction ,seed)
// true have repetition
// false do not have repetition
// fraction 0 to 1, no. of sample in o/p
// seed result same if it has the same value

// COMMAND ----------

val a = sc.parallelize(1 to 1000)

// COMMAND ----------

a.sample(false, 0.2,100).collect

// COMMAND ----------

a.sample(false,0.1,100).collect

// COMMAND ----------

val a = sc.parallelize(List(1,2,1,1,1,2))

// COMMAND ----------

a.sample(true,0.5,15).collect

// COMMAND ----------

val a = sc.parallelize(1 to 7)

// COMMAND ----------

val b = sc.parallelize( 5 to 10)

// COMMAND ----------

a.union(b).collect

// COMMAND ----------

a.intersection(b).collect

// COMMAND ----------

a.union(b).distinct.collect

// COMMAND ----------

val a = sc.parallelize(1 to 9,3)

// COMMAND ----------

a.mapPartitions(x=>List(x.next).iterator).collect

// COMMAND ----------

val a = sc.parallelize(1 to 9,4)

// COMMAND ----------

a.mapPartitions(x=>List(x.next).iterator).collect

// COMMAND ----------

def pra(index:Int, iter:Iterator[(Int)]) : Iterator[String] =
{
  iter.toList.map(x => x + " " + index).iterator
}

// COMMAND ----------

val a = sc.parallelize(List(1,2,3,4,5,6),3)

// COMMAND ----------

a.mapPartitionsWithIndex(pra).collect

// COMMAND ----------

def isPrime(num:Int): Boolean = 
(num > 1) && !(2 to scala.math.sqrt(num).toInt).exists(x=>
num %x == 0)

// COMMAND ----------

val a = sc.parallelize(1 to 10)
val even = a.filter(x=> (x % 2 == 0)).map(x => x*x).sum

// COMMAND ----------

val odd = a.filter(x=> (x % 2 != 0)).map(x => x*x).sum

// COMMAND ----------

val prime=a.filter(isPrime).map(x=>x*x).sum

// COMMAND ----------

println("Sum of Odd is " +odd)
println("Sum of EVEN is " +even)
println("Sum of PRIME is " +prime)


// COMMAND ----------

val b = a.foreach(isPrime)

// COMMAND ----------

a.filter(isPrime).collect

// COMMAND ----------

//Read a file with multiple lines inside and perform the following to get the word count

val data=sc.textFile("dbfs:/FileStore/shared_uploads/samir_mece@yahoo.com/test.txt") 
data.collect
val splitdata = data.flatMap(line => line.split(" "))
val mapdata = splitdata.map(word => (word,1))
mapdata.collect
val reducedata = mapdata.reduceByKey(_+_)
reducedata.collect

// COMMAND ----------

reducedata.count

// COMMAND ----------

val splitdata = data.flatMap(line => line.split(""))
splitdata.collect
val mapdata = splitdata.map(word => (word,1))
mapdata.collect
val reducedata = mapdata.reduceByKey(_+_)
reducedata.collect

// COMMAND ----------

val data=sc.textFile("dbfs:/FileStore/shared_uploads/samir_mece@yahoo.com/test.txt") 

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5], numSlices=4)  # Creating an RDD with 4 partitions
// MAGIC print(rdd.getNumPartitions())

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])  # Creating an RDD with default partitions
// MAGIC print(rdd.getNumPartitions())

// COMMAND ----------

// MAGIC %python
// MAGIC
// MAGIC file_rdd = sc.textFile("dbfs:/FileStore/shared_uploads/samir_mece@yahoo.com/test.txt")  # RDD from HDFS
// MAGIC print(file_rdd.getNumPartitions()) 

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = file_rdd.repartition(6)  # Increase to 6 partitions
// MAGIC df = rdd.coalesce(2)       # Reduce to 2 partitions

// COMMAND ----------

// MAGIC %python
// MAGIC # Example in PySpark
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5, 6,7], numSlices=3)  # 3 partitions
// MAGIC glom_rdd = rdd.glom()  # Group elements by partition
// MAGIC print(glom_rdd.collect())  # Collect and print partition data
// MAGIC
// MAGIC
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC for partition in glom_rdd.collect():
// MAGIC     print("Partition contents:", partition)
// MAGIC partition_sums = glom_rdd.map(lambda partition: sum(partition))
// MAGIC print(partition_sums.collect())

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([('a', 1), ('b', 2), ('c', 3), ('d', 4)], numSlices=2)
// MAGIC glom_rdd = rdd.glom()
// MAGIC print(glom_rdd.collect())

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])

// COMMAND ----------

// MAGIC %python
// MAGIC key = "map"
// MAGIC rdd = sc.parallelize([1,2,3,4,5])
// MAGIC result = rdd.map(lambda x: x * 2 if key == "map" else x)  
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC key = "map"
// MAGIC # Applying flatMap
// MAGIC result = rdd.flatMap(lambda x: [x * 2] if key == "map" else [x])
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC
// MAGIC # Applying filter
// MAGIC result = rdd.filter(lambda x: x * 2 if key == "map" else x)  # Example modification
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC
// MAGIC # Applying mapPartitions
// MAGIC #result = rdd.mapPartitions(lambda x: x * 2 if key == "map" else x)  # Example modification in some material it would be like this but it don't work as python requires iterator to be used like mentioned below
// MAGIC result = rdd.mapPartitions(lambda iterator: (x * 2 for x in iterator) if key == "map" else iterator)
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1,1,1, 2,  3, 4, 5])
// MAGIC key = "map"
// MAGIC
// MAGIC # Corrected groupBy function
// MAGIC result = rdd.groupBy(lambda x: x * 2 if key == "map" else x)
// MAGIC
// MAGIC # Convert grouped result to a readable format
// MAGIC output = [(k, list(v)) for k, v in result.collect()]
// MAGIC
// MAGIC print(output)
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1,1,1, 2, 3, 4, 5])
// MAGIC
// MAGIC # Applying keyBy
// MAGIC result = rdd.keyBy(lambda x: x * 2 if key == "map" else x)  # Example modification
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1,1,2,2, 3,3, 4, 5])
// MAGIC key = "map"
// MAGIC
// MAGIC # Convert RDD into key-value pairs (assigning 1 as value to each key)
// MAGIC pair_rdd = rdd.map(lambda x: (x, 1))
// MAGIC
// MAGIC # Apply reduceByKey with correct function
// MAGIC result = pair_rdd.reduceByKey(lambda a, b: (a + b) * 2 if key == "map" else a + b)
// MAGIC
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC key = "map"
// MAGIC
// MAGIC # Convert RDD into key-value pairs (assign each value a duplicate key)
// MAGIC pair_rdd = rdd.map(lambda x: (x, x))  
// MAGIC
// MAGIC # Apply sortByKey() with optional transformation
// MAGIC result = pair_rdd.sortByKey(ascending=False if key == "map" else False)
// MAGIC
// MAGIC print(result.collect())

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC
// MAGIC # Applying sortBy
// MAGIC result = rdd.sortBy(lambda x: x * 2 if key == "map" else x)  # Example modification
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC key = "map"
// MAGIC
// MAGIC # Create another RDD with transformed values
// MAGIC transformed_rdd = rdd.map(lambda x: x * 2) if key == "map" else rdd
// MAGIC
// MAGIC # Use union() to combine the original and transformed RDDs
// MAGIC result = rdd.union(transformed_rdd)
// MAGIC
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 1,2])  # Added some duplicates
// MAGIC key = "map"
// MAGIC
// MAGIC # Apply transformation conditionally before distinct()
// MAGIC transformed_rdd = rdd.map(lambda x: x * 2) if key == "map" else rdd
// MAGIC
// MAGIC # Remove duplicates
// MAGIC result = transformed_rdd.distinct()
// MAGIC
// MAGIC print(result.collect())
// MAGIC
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC key = "map"
// MAGIC
// MAGIC # Create another RDD with transformed values
// MAGIC rdd2 = rdd.map(lambda x: x * 2) if key == "map" else rdd
// MAGIC
// MAGIC # Apply cartesian product
// MAGIC result = rdd.cartesian(rdd2)
// MAGIC
// MAGIC print(result.collect())
// MAGIC
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5], 4)  # Initially, 4 partitions
// MAGIC key = "map"
// MAGIC rdd2 = rdd.map(lambda x: x * 2) if key == "map" else rdd
// MAGIC print(rdd2.getNumPartitions())
// MAGIC # Determine the number of partitions dynamically
// MAGIC numPartitions = 2 if key == "map1" else rdd.getNumPartitions()
// MAGIC
// MAGIC # Apply coalesce to reduce partitions
// MAGIC result = rdd.coalesce(numPartitions)
// MAGIC
// MAGIC print(f"Number of partitions after coalesce: {result.getNumPartitions()}")
// MAGIC print(result.collect())
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5], 100)  # Initially, 2 partitions
// MAGIC key = "map"
// MAGIC
// MAGIC # Determine the number of partitions dynamically
// MAGIC numPartitions = 4 if key == "map" else rdd.getNumPartitions()
// MAGIC
// MAGIC # Apply repartition to increase or decrease partitions
// MAGIC result = rdd.repartition(numPartitions)
// MAGIC
// MAGIC print(f"Number of partitions after repartition: {result.getNumPartitions()}")
// MAGIC print(result.collect())
// MAGIC
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC key = "map"
// MAGIC
// MAGIC # Create another RDD with transformed values
// MAGIC rdd2 = rdd.map(lambda x: x * 3) if key == "map" else rdd
// MAGIC
// MAGIC # Apply zip to pair original values with transformed values
// MAGIC result = rdd.zip(rdd2)
// MAGIC
// MAGIC print(result.collect())
// MAGIC
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC rdd = sc.parallelize([1, 2, 3, 4, 5])
// MAGIC key = "map"
// MAGIC
// MAGIC # Conditionally transform values before splitting
// MAGIC transformed_rdd = rdd.map(lambda x: x * 2) if key == "map" else rdd
// MAGIC
// MAGIC # Apply randomSplit with weights
// MAGIC splits = transformed_rdd.randomSplit([0.4, 0.6], seed=42)
// MAGIC
// MAGIC # Collect results
// MAGIC print("Split 1:", splits[0].collect())
// MAGIC print("Split 2:", splits[1].collect())
// MAGIC
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC # Applying collect
// MAGIC result = rdd.collect()
// MAGIC print(result)
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC # Applying count
// MAGIC result = rdd.count()
// MAGIC print(result)
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC # Applying first
// MAGIC result = rdd.first()
// MAGIC print(result)
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC # Applying take
// MAGIC result = rdd.take(2)
// MAGIC print(result)
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC # Applying reduce
// MAGIC result = rdd.reduce()
// MAGIC print(result)
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC # Applying fold
// MAGIC result = rdd.fold()
// MAGIC print(result)
// MAGIC

// COMMAND ----------

// MAGIC %python
// MAGIC # Applying countByKey
// MAGIC result = rdd.countByKey()
// MAGIC print(result)
// MAGIC

// COMMAND ----------

# Applying foreach
result = rdd.foreach()
print(result)


// COMMAND ----------

# Applying saveAsTextFile
result = rdd.saveAsTextFile()
print(result)

