# Databricks notebook source
# MAGIC %md
# MAGIC # Data Processing using Pyspark

# COMMAND ----------

#import SparkSession
from pyspark.sql import SparkSession

# COMMAND ----------

#create spark session object
spark=SparkSession.builder.appName('data_processing').getOrCreate()

# COMMAND ----------

# Load csv Dataset 
df=spark.read.csv('dbfs:/FileStore/tables/sample_data.csv',inferSchema=True,header=True)

# COMMAND ----------

#columns of dataframe
df.columns

# COMMAND ----------

#check number of columns
len(df.columns)

# COMMAND ----------

#number of records in dataframe
df.count()

# COMMAND ----------

#shape of dataset
print((df.count(),len(df.columns)))

# COMMAND ----------

#printSchema
df.printSchema()

# COMMAND ----------

#fisrt few rows of dataframe
df.show(5)

# COMMAND ----------

#select only 2 columns
df.select('age','mobile').show(5)

# COMMAND ----------

#info about dataframe
df.describe().show()

# COMMAND ----------

from pyspark.sql.types import StringType,DoubleType,IntegerType

# COMMAND ----------

#with column
df.withColumn("age_after_10_yrs",(df["age"]+10)).show(10,False)

# COMMAND ----------

df.withColumn('age_double',df['age'].cast(DoubleType())).show(10,False)

# COMMAND ----------

#with column
df.withColumn("age_after_10_yrs",(df["age"]+10)).show(10,False)

# COMMAND ----------

#filter the records 
df.filter(df['mobile']=='Vivo').show()

# COMMAND ----------

#filter the records 
df.filter(df['mobile']=='Vivo').select('age','ratings','mobile').show()

# COMMAND ----------

#filter the multiple conditions
df.filter(df['mobile']=='Vivo').filter(df['experience'] >10).show()

# COMMAND ----------

#filter the multiple conditions
df.filter((df['mobile']=='Vivo')&(df['experience'] >10)).show()

# COMMAND ----------

#Distinct Values in a column
df.select('mobile').distinct().show()

# COMMAND ----------

#distinct value count
df.select('mobile').distinct().count()

# COMMAND ----------

df.groupBy('mobile').count().show(5,False)

# COMMAND ----------

# Value counts
df.groupBy('mobile').count().orderBy('count',ascending=False).show(5,False)

# COMMAND ----------

# Value counts
df.groupBy('mobile').mean().show(5,False)

# COMMAND ----------

df.groupBy('mobile').sum().show(5,False)

# COMMAND ----------

# Value counts
df.groupBy('mobile').max().show(5,False)

# COMMAND ----------

# Value counts
df.groupBy('mobile').min().show(5,False)

# COMMAND ----------

#Aggregation
df.groupBy('mobile').agg({'experience':'sum'}).show(5,False)

# COMMAND ----------

# UDF
from pyspark.sql.functions import udf


# COMMAND ----------

#normal function 
def price_range(brand):
    if brand in ['Samsung','Apple']:
        return 'High Price'
    elif brand =='MI':
        return 'Mid Price'
    else:
        return 'Low Price'

# COMMAND ----------

#create udf using python function
brand_udf=udf(price_range,StringType())
#apply udf on dataframe
df.withColumn('price_range',brand_udf(df['mobile'])).show(10,False)

# COMMAND ----------

#using lambda function
age_udf = udf(lambda age: "young" if age <= 30 else "senior", StringType())
#apply udf on dataframe
df.withColumn("age_group", age_udf(df.age)).show(10,False)

# COMMAND ----------

#pandas udf
from pyspark.sql.functions import pandas_udf, PandasUDFType

# COMMAND ----------

#create python function
def remaining_yrs(age):
    yrs_left=100-age

    return yrs_left

# COMMAND ----------

#create udf using python function
length_udf = pandas_udf(remaining_yrs, IntegerType())
#apply pandas udf on dataframe
df.withColumn("yrs_left", length_udf(df['age'])).show(10,False)

# COMMAND ----------

#udf using two columns 
def prod(rating,exp):
    x=rating*exp
    return x

# COMMAND ----------

#create udf using python function
prod_udf = pandas_udf(prod, DoubleType())
#apply pandas udf on multiple columns of dataframe
df.withColumn("product", prod_udf(df['ratings'],df['experience'])).show(10,False)

# COMMAND ----------

#duplicate values
df.count()

# COMMAND ----------

#drop duplicate values
df=df.dropDuplicates()

# COMMAND ----------

#validate new count
df.count()

# COMMAND ----------

#drop column of dataframe
df_new=df.drop('mobile')

# COMMAND ----------

df_new.show(10)

# COMMAND ----------

# saving file (csv)

# COMMAND ----------

!pwd
!ls
#current working directory
#dbutils.fs.ls(dir)
#dbutils.fs.ls

# COMMAND ----------

#target directory 
write_uri='/home/jovyan/work/df_csv'

# COMMAND ----------

#save the dataframe as single csv 
df.coalesce(1).write.format("csv").option("header","true").save(write_uri)

# COMMAND ----------

# parquet

# COMMAND ----------

#target location
parquet_uri='/home/jovyan/work/df_parquet'

# COMMAND ----------

#save the data into parquet format 
df.write.format('parquet').save(parquet_uri)

# COMMAND ----------

# MAGIC %scala
# MAGIC val input1 = Seq(("Big",1),("Data",3),("big",4),("Big",4),("data",2),("big",1),("data",6))
# MAGIC val input2 = sc.parallelize(input1)
# MAGIC val input3 = input2.reduceByKey((x,y)=>x+y).collect

# COMMAND ----------


