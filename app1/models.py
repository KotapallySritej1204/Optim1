from django.db import models




class Vendor(models.Model):
    username = models.CharField(max_length=150, unique=True, null=True, blank=True) 
    store_name = models.CharField(max_length=255)
    email = models.EmailField(unique=True,null=True, blank=True)
    password = models.CharField(max_length=128,null=True, blank=True)  # Store hashed password
    # Add more vendor-specific fields as needed

    

class UserProfile(models.Model):
    username = models.CharField(max_length=150, unique=True, null=True, blank=True)  # Separate username field
    email = models.EmailField(unique=True, null=True, blank=True)
    password = models.CharField(max_length=128, null=True, blank=True)  # Store hashed password
    # Add more user-specific fields as needed




class Product(models.Model):
    vendor = models.ForeignKey(Vendor, on_delete=models.CASCADE)
    title = models.CharField(max_length=255)
    description = models.TextField()
    price = models.DecimalField(max_digits=10, decimal_places=2)
    category = models.CharField(max_length=100)
    image = models.ImageField(upload_to='product_images/', null=True, blank=True)



class Order(models.Model):
    username = models.CharField(max_length=150, unique=True, null=True, blank=True) 
    product = models.ForeignKey(Product, on_delete=models.CASCADE)
    timestamp = models.DateTimeField(auto_now_add=True)


